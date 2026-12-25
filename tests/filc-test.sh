#!/bin/bash
# Build and run every tests/filc program against tests/filc/EXPECT.
# In-tree: ./tcc and the -filc runtime files sit next to tests/.
set -u

usage() {
    echo "usage: tests/filc-test.sh [-j jobs]" >&2
    exit 2
}

JOBS=""
while [ $# -gt 0 ]; do
    case "$1" in
        -j)
            [ $# -ge 2 ] || usage
            JOBS=$2
            shift 2
            ;;
        -j*)
            JOBS=${1#-j}
            shift
            ;;
        -h|--help)
            usage
            ;;
        *)
            usage
            ;;
    esac
done

if [ -z "$JOBS" ]; then
    JOBS=$(nproc 2>/dev/null || echo 1)
fi
case "$JOBS" in
    ''|*[!0-9]*|0) usage ;;
esac

SCRIPT_DIR=$(CDPATH= cd -- "$(dirname -- "$0")" && pwd)
ROOT=$(CDPATH= cd -- "$SCRIPT_DIR/.." && pwd)
SRC="$ROOT/tests/filc"
EXPECT="$SRC/EXPECT"
TCC="$ROOT/tcc"
TIMEOUT_SEC=30
NODUMP_CC=${CC:-cc}

if [ ! -x "$TCC" ] || [ ! -f "$ROOT/filc_rt.o" ] || [ ! -f "$ROOT/libtcc1-filc.a" ]; then
    echo "filc-test: need an in-tree build (./tcc and runtime files next to tests/)" >&2
    exit 2
fi
if ! command -v python3 >/dev/null 2>&1; then
    echo "filc-test: python3 is required to distinguish signals from exit status" >&2
    exit 2
fi
if ! command -v "$NODUMP_CC" >/dev/null 2>&1; then
    echo "filc-test: $NODUMP_CC is required to build the host core-dump guard" >&2
    exit 2
fi
# Do not lower RLIMIT_CORE here: bash ulimit sets the hard limit too,
# and libc_rl_ok raises the soft core limit. The host preload marks
# aborting programs undumpable so a piped core_pattern handler is skipped.
if [ ! -f "$EXPECT" ]; then
    echo "filc-test: missing $EXPECT" >&2
    exit 2
fi

WORKDIR=$(mktemp -d "${TMPDIR:-/tmp}/filc-test.XXXXXX") || exit 2
cleanup() {
    rm -rf "$WORKDIR"
}
trap cleanup EXIT

FAILDIR="$ROOT/tests/filc-out"
rm -rf "$FAILDIR"
mkdir -p "$FAILDIR" "$WORKDIR/bin" "$WORKDIR/so" "$WORKDIR/status"

# Load EXPECT: name -> host/nostd result and extras.
declare -A HOST_RES NOSTD_RES HOST_EXTRA NOSTD_EXTRA
while IFS= read -r line || [ -n "$line" ]; do
    case "$line" in
        ''|\#*) continue ;;
    esac
    # shellcheck disable=SC2086
    set -- $line
    [ $# -ge 3 ] || {
        echo "filc-test: bad EXPECT line: $line" >&2
        exit 2
    }
    name=$1
    mode=$2
    result=$3
    shift 3
    extras=$*
    case "$mode" in
        host)
            HOST_RES[$name]=$result
            HOST_EXTRA[$name]=$extras
            ;;
        nostd)
            NOSTD_RES[$name]=$result
            NOSTD_EXTRA[$name]=$extras
            ;;
        *)
            echo "filc-test: bad mode in EXPECT: $line" >&2
            exit 2
            ;;
    esac
    case "$result" in
        ok|abort) ;;
        skip:*)
            reason=${result#skip:}
            if [ -z "$reason" ]; then
                echo "filc-test: skip needs a reason: $line" >&2
                exit 2
            fi
            ;;
        *)
            echo "filc-test: bad result in EXPECT: $line" >&2
            exit 2
            ;;
    esac
done < "$EXPECT"

# Every .c file needs both mode lines.
missing=0
NAMES=()
while IFS= read -r path; do
    name=$(basename "$path" .c)
    NAMES+=("$name")
    if [ -z "${HOST_RES[$name]+x}" ] || [ -z "${NOSTD_RES[$name]+x}" ]; then
        echo "FAIL $name: no EXPECT line" 
        missing=1
    fi
done < <(find "$SRC" -maxdepth 1 -type f -name '*.c' | LC_ALL=C sort)

if [ "$missing" -ne 0 ]; then
    echo "filc-test: EXPECT is missing one or more programs" >&2
    # still continue? assignment: a program with no EXPECT line fails the run
fi

build_so() {
    local spec=$1
    local out=$2
    local needed=0
    local base=$spec
    case "$spec" in
        *+needed)
            needed=1
            base=${spec%+needed}
            ;;
    esac
    local src="$SRC/$base.c"
    local obj="$WORKDIR/so/$(basename "$out" .so).$base.o"
    if [ ! -f "$src" ]; then
        echo "missing shared-object source $src" >&2
        return 1
    fi
    "$TCC" -B"$ROOT" -filc -c "$src" -o "$obj" || return 1
    if [ "$needed" -eq 1 ]; then
        "$TCC" -B"$ROOT" -shared -nostdlib "$obj" -o "$out" -lc || return 1
    else
        "$TCC" -B"$ROOT" -shared -nostdlib "$obj" -o "$out" || return 1
    fi
}

# Run one program in one mode. Writes status: pass|fail|skip
run_mode() {
    local name=$1
    local mode=$2
    local result=$3
    local extras=$4
    local logbase="$WORKDIR/bin/${name}_$mode"
    local compile_log="$logbase.compile"
    local run_out="$logbase.out"
    local run_err="$logbase.err"
    local bin="$logbase.bin"

    case "$result" in
        skip:*)
            echo skip > "$WORKDIR/status/${name}_$mode"
            return 0
            ;;
    esac

    local -a cmd=("$TCC" -B"$ROOT" -filc)
    if [ "$mode" = nostd ]; then
        cmd+=(-nostdlib)
    fi
    cmd+=("$SRC/$name.c")

    local so_path=""
    local -a args=()
    local -a envargs=()
    local extra
    for extra in $extras; do
        case "$extra" in
            with:*)
                cmd+=("$SRC/${extra#with:}.c")
                ;;
            so:*)
                so_path="$WORKDIR/so/${name}_$mode.so"
                if ! build_so "${extra#so:}" "$so_path" >"$logbase.so" 2>&1; then
                    echo fail > "$WORKDIR/status/${name}_$mode"
                    echo "so-build-failed" > "$logbase.why"
                    return 0
                fi
                ;;
            arg:*)
                local aval=${extra#arg:}
                if [ "$aval" = "@so" ]; then
                    if [ -z "$so_path" ]; then
                        echo fail > "$WORKDIR/status/${name}_$mode"
                        echo "arg:@so-without-so" > "$logbase.why"
                        return 0
                    fi
                    args+=("$so_path")
                else
                    args+=("$aval")
                fi
                ;;
            env:*)
                envargs+=("${extra#env:}")
                ;;
            *)
                echo fail > "$WORKDIR/status/${name}_$mode"
                echo "bad-extra-$extra" > "$logbase.why"
                return 0
                ;;
        esac
    done

    if [ "$mode" = host ]; then
        cmd+=(-lm)
    fi
    cmd+=(-o "$bin")

    if ! "${cmd[@]}" >"$compile_log" 2>&1; then
        echo fail > "$WORKDIR/status/${name}_$mode"
        echo "compile-failed" > "$logbase.why"
        return 0
    fi

    local rc kind
    local -a pyargs=("$TIMEOUT_SEC" "$bin" "$run_out" "$run_err")
    local e
    for e in "${envargs[@]}"; do
        pyargs+=("ENV=$e")
    done
    pyargs+=("--")
    pyargs+=("${args[@]}")
    # python distinguishes a signal from an exit status such as 144.
    # Host programs abort with a signal; LD_PRELOAD keeps that abort
    # from waiting on a core-dump handler.
    rc=$(
        cd "$ROOT" || exit 2
        if [ "$mode" = host ]; then
            LD_PRELOAD="$NODUMP_SO${LD_PRELOAD:+:$LD_PRELOAD}"
            export LD_PRELOAD
        fi
        python3 - "${pyargs[@]}" <<'PY'
import os, subprocess, sys
timeout = int(sys.argv[1])
binary = sys.argv[2]
out_path = sys.argv[3]
err_path = sys.argv[4]
rest = sys.argv[5:]
env = os.environ.copy()
args = []
seen_dash = False
for item in rest:
    if not seen_dash:
        if item == "--":
            seen_dash = True
            continue
        if item.startswith("ENV=") and "=" in item[4:]:
            k, v = item[4:].split("=", 1)
            env[k] = v
        continue
    args.append(item)
try:
    with open(out_path, "wb") as out, open(err_path, "wb") as err:
        p = subprocess.Popen([binary] + args, stdout=out, stderr=err,
                             stdin=subprocess.DEVNULL, env=env)
        try:
            rc = p.wait(timeout=timeout)
        except subprocess.TimeoutExpired:
            p.kill()
            try:
                p.wait(timeout=5)
            except subprocess.TimeoutExpired:
                pass
            print("timeout")
            sys.exit(0)
    if rc < 0:
        print("signal:%d" % (-rc))
    else:
        print("exit:%d" % rc)
except OSError:
    print("error")
PY
    )

    case "$rc" in
        timeout)
            kind=timeout
            ;;
        signal:*)
            kind=abort
            ;;
        exit:0)
            kind=ok
            ;;
        exit:134)
            # Freestanding abort() exits 134 instead of raising SIGABRT.
            kind=abort
            ;;
        exit:*)
            kind=exit
            ;;
        *)
            kind=error
            ;;
    esac

    if [ "$kind" = "$result" ]; then
        echo pass > "$WORKDIR/status/${name}_$mode"
        rm -f "$bin"
    else
        echo fail > "$WORKDIR/status/${name}_$mode"
        echo "expected-$result-got-$rc" > "$logbase.why"
    fi
}

run_program() {
    local name=$1
    local mode result extras
    for mode in host nostd; do
        if [ "$mode" = host ]; then
            result=${HOST_RES[$name]-}
            extras=${HOST_EXTRA[$name]-}
        else
            result=${NOSTD_RES[$name]-}
            extras=${NOSTD_EXTRA[$name]-}
        fi
        if [ -z "$result" ]; then
            echo fail > "$WORKDIR/status/${name}_$mode"
            continue
        fi
        run_mode "$name" "$mode" "$result" "$extras"
    done
}

NODUMP_SO="$WORKDIR/nodump.so"
if ! "$NODUMP_CC" -shared -fPIC "$ROOT/tests/filc-nodump.c" -o "$NODUMP_SO"; then
    echo "filc-test: failed to build host core-dump guard" >&2
    exit 2
fi

echo "filc-test: running ${#NAMES[@]} programs with $JOBS jobs"

# Modes of one program run sequentially; programs run in parallel.
running=0
done_n=0
total=${#NAMES[@]}
for name in "${NAMES[@]}"; do
    run_program "$name" &
    running=$((running + 1))
    if [ "$running" -ge "$JOBS" ]; then
        wait -n || true
        running=$((running - 1))
        done_n=$((done_n + 1))
        if [ $((done_n % 100)) -eq 0 ] || [ "$done_n" -eq "$total" ]; then
            echo "filc-test: $done_n/$total programs"
        fi
    fi
done
wait
if [ "$done_n" -ne "$total" ]; then
    echo "filc-test: $total/$total programs"
fi

pass=0
fail=0
skip=0
failed_any=$missing

keep_fail_logs() {
    local name=$1
    local mode=$2
    local dest="$FAILDIR/${name}_$mode"
    mkdir -p "$dest"
    local logbase="$WORKDIR/bin/${name}_$mode"
    [ -f "$logbase.compile" ] && cp "$logbase.compile" "$dest/"
    [ -f "$logbase.out" ] && cp "$logbase.out" "$dest/"
    [ -f "$logbase.err" ] && cp "$logbase.err" "$dest/"
    [ -f "$logbase.so" ] && cp "$logbase.so" "$dest/"
    [ -f "$logbase.why" ] && cp "$logbase.why" "$dest/"
}

for name in "${NAMES[@]}"; do
    for mode in host nostd; do
        st=$(cat "$WORKDIR/status/${name}_$mode" 2>/dev/null || echo fail)
        case "$st" in
            pass) pass=$((pass + 1)) ;;
            skip) skip=$((skip + 1)) ;;
            *)
                fail=$((fail + 1))
                failed_any=1
                why=$(cat "$WORKDIR/bin/${name}_$mode.why" 2>/dev/null || echo failed)
                if [ -z "${HOST_RES[$name]+x}" ] || [ -z "${NOSTD_RES[$name]+x}" ]; then
                    echo "FAIL $name $mode: no EXPECT line"
                else
                    echo "FAIL $name $mode: $why (logs in tests/filc-out/${name}_$mode)"
                fi
                keep_fail_logs "$name" "$mode"
                ;;
        esac
    done
done

echo "filc-test: pass $pass  fail $fail  skip $skip"

if [ "$failed_any" -ne 0 ]; then
    exit 1
fi
exit 0
