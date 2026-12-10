# Fil-TCC 0.2.1

Fil-TCC is [TinyCC](https://github.com/TinyCC/tinycc) plus an optional
`-filc` memory-safety mode. The mode is off unless you pass `-filc`.
A pointer stays a normal 64-bit address. Each object also has a
capability: a lower bound and, lazily, one capability word per 8
payload bytes. An out-of-bounds access or a use after free panics.
An integer store does not create or clear a capability.

This is not the [Fil-C](https://github.com/pizlonator/fil-c) compiler.
Fil-C is a clang/LLVM toolchain that recompiles libc. Fil-TCC's
destination is libc, libdl, libpthread, the C startup files,
programs, kernels, and desktops compiled with `-filc`, so the checks
sit inside that code. Release 0.2.1 has the compiler, a
freestanding link, a startup file, constructors, a small libc, a
small libdl, and a small libpthread compiled with `-filc`. A full
libc comes next.
Ordinary `-filc` links the host copies. `lib/filc_rt.c` is compiled
without `-filc`.

`-filc -nostdlib` is the start of that libc. The trusted runtime,
the checked helpers, and `filc_crt.a` are linked. Host crt and host
libc are not. `filc_crt.a` supplies `_start` when the program does
not: it aligns the stack, runs `.preinit_array` and `.init_array`,
and calls `main(argc, argv, envp)`. `main` covers `argv`, `envp`,
and each string. A program that defines `_start` keeps that entry
and does not run the arrays. `.fini_array` runs from `exit`,
including when `main` returns. A destructor that calls `exit`
runs once.
`filc_host.o` supplies the libc names the runtime still uses.
`filc_libc.a` is compiled with `-filc` and supplies `malloc`,
`free`, `calloc`, `realloc`, `strlen`, `memcpy`, `memmove`,
`memset`, `memcmp`, `write`, `open`, `read`, `close`, `lseek`,
and `exit` when the program does not define them. `open`, `read`,
`close`, and `lseek` return the kernel result. A missing file is
`-2`. They do not set `errno`. `read` of 8 bytes from a 4-byte
object aborts with size=1. A path with no NUL aborts with size=1.
A null path panics `null capability`. `tests/filc/libc_io_ok.c`
creates a file, reads it back, and prints `hi`. The checks are
inside the libc bodies. The runtime's own `open`, `read`, `close`,
and `lseek` are `filc_host_*`. Hosted `-filc` links `filc_ioglue.o`,
which calls the host libc. A program that
defines `malloc` keeps its own. Calls are not rewritten to host
wrappers. Loads and stores are still checked. `filc_syscall` is the
kernel entry. `filc_malloc` mints an object whose pointer is the
lower. `tests/filc/mini_libc.c` defines `malloc`, fills a 4-byte
object, and prints `hi`. `tests/filc/libc_ok.c` uses the small libc
and prints `hi`. `tests/filc/ctor_ok.c` prints `MDC`: two
constructors, then `main`, then two destructors in reverse.
`filc_libdl.a` is compiled with `-filc` and supplies `dlopen`,
`dlsym`, `dlclose`, and `dlerror` together, as one archive member.
`filc_so.o` is the loader. It is compiled without `-filc` and
linked into every `-filc -nostdlib` program. It loads one x86_64
`ET_DYN` with a SysV hash and no `DT_NEEDED`, applies
`R_X86_64_RELATIVE`, `R_X86_64_64`, `R_X86_64_GLOB_DAT`,
`R_X86_64_JUMP_SLOT`, and `R_X86_64_PC32`, and binds immediately.
`RTLD_NEXT` returns NULL. A missing file, a file that is not that
kind of object, and an unknown symbol return NULL. `dlerror` is
read-only. A bad or closed handle panics `bad capability`. A path
with no NUL aborts with size=1. Build the object with
`tcc -filc -c`, then `tcc -shared -nostdlib` without `-filc`, so
its `filc_*` calls use this program's runtime. `tcc -filc -shared`
links a second runtime. `tests/filc/dlns_ok.c` loads that object,
calls `filc_dl_answer`, and prints `7`. A function there that
writes one byte past a 4-byte local aborts with size=1. Reading
the first byte of the function pointer aborts with size=1.
`dlclose` unmaps the object and does not revoke a pointer already
returned. Constructors in the object do not run. The runtime's
own `dl*` calls are `filc_host_dl*` and return 0 on this link.
Hosted `-filc` links `filc_dlglue.o` instead, and that calls host
libdl.
`filc_libpthread.a` supplies `pthread_create`, `pthread_join`,
`pthread_self`, `pthread_mutex_init`, `pthread_mutex_lock`, and
`pthread_mutex_unlock` together, as one archive member compiled
with `-filc`. The clone and the futex live in `filc_thr.c`, which
is compiled without `-filc` and is the second member. `attr` is not read. A mutex is 16
writable bytes and is not recursive. A null thread pointer panics
`null capability`. A start routine that is not a function panics
`not a function`. An unknown id or a second join panics
`bad capability`. A 4-byte mutex aborts with size=16. A 4-byte
join slot aborts with size=8. One byte past a 4-byte local in the
child aborts with size=1. Join unmaps the stack and the TLS block.
The thread page stays mapped. The collector does not suspend or
scan these threads. The runtime's own pthread calls are weak
`filc_host_pthread*` bodies: the lock is a recursive futex,
`pthread_sigmask` and `pthread_kill` do nothing, and `pthread_self`
returns 1. Hosted `-filc` links `filc_ptglue.o` instead, and that
calls host libpthread. `tests/filc/pt_ok.c` prints `7`.
`tests/filc/pt_mu_ok.c` prints `ok`.

## Version

| | |
| --- | --- |
| Fil-TCC | 0.2.1, git tag `v0.2.1` |
| TinyCC base | 0.9.28rc |
| Base commit | [`e23dabed154a8495f3ac1ff3cc9d04fa1c207893`](https://github.com/TinyCC/tinycc/commit/e23dabed154a8495f3ac1ff3cc9d04fa1c207893) (mob, 2026-10-16) |

`tcc -dumpversion` prints `0.9.28rc`. `tcc -v` also prints
`fil-tcc 0.2.1`. The base version is `VERSION` and, after
`./configure`, `TCC_VERSION` in `config.h`. `FILTCC_VERSION` is in
`tcc.h`.

## License

Fil-TCC is a modified TinyCC. It is distributed under the GNU Lesser
General Public License, version 2 or any later version, as the source
headers state. The license text in [`COPYING`](COPYING) is version
2.1. The same terms cover `lib/filc_rt.c` and the `-filc` tests.

TinyCC is Copyright (C) 2001-2006 Fabrice Bellard and the TinyCC
contributors. Upstream is <https://github.com/TinyCC/tinycc> and
<https://repo.or.cz/tinycc.git>.

[`RELICENSING`](RELICENSING) is upstream's unfinished request to move
TinyCC to an MIT-style license. The list is not complete: at least
one author declined for `arm-gen.c`, and some entries are unmarked.
This fork does not relicense that code. The license stays LGPL.

### Fil-C

The `-filc` design follows the published InvisiCaps model:

- Author: Filip Pizlo
- Project: <https://github.com/pizlonator/fil-c>
- Description: <https://fil-c.org/invisicaps>

No Fil-C source is in this repository. The Fil-C compiler is LLVM and
is under the LLVM license. The Fil-C runtime is libpas, copyright
Apple Inc., Epic Games, Inc., and Filip Pizlo, under the BSD-style
license in `libpas/LICENSE.txt` in that repository. Those licenses
apply to that code. They do not cover Fil-TCC, because this tree does
not copy it. The implementation in `lib/filc_rt.c`, the compiler
changes, and `tests/filc/` was written here.

## Other attribution

Warning and error colors follow Nicolas Sauzede's TinyCC mob branch
`mob_nsauzede/colored_warning_error`
([`70f8148b192103e5ec023fc19788c9904fd20295`](https://repo.or.cz/tinycc.git/commit/70f8148b192103e5ec023fc19788c9904fd20295)).
Help-text coloring was added in this fork. Color is off when
`NO_COLOR` is set, when `TERM` is `dumb`, or when the stream is not a
terminal (<https://no-color.org/>).

The original TinyCC readme is [`README`](README). Build notes for
Windows are `win32/tcc-win32.txt`.

## Build

```sh
./configure
make
make -C lib ../filc_rt.o
```

`make` builds the compiler with the host compiler. It does not rebuild
`filc_rt.o`. From this directory, pass `-B.` so the compiler finds its
libraries:

```sh
./tcc -B. hello.c
./tcc -B. -filc hello.c
```

`libtcc1.a` stays uninstrumented, so a program built without `-filc`
is ordinary TinyCC. Instrumented compiler helpers are
`libtcc1-filc.a`, and they are linked only for `-filc`.

`-run` cannot execute a `-filc` program. The runtime uses
thread-local storage, which `tcc -run` does not provide.

## What `-filc` checks

Direct and indirect calls to a large subset of libc are checked:
strings, memory, stdio, wide and multibyte conversion, `malloc`,
`dlopen` and the related functions, `aligned_alloc`, and the numeric conversions that
the tests cover. Direct `printf`, `vprintf`, and a call through a
function pointer check a positional `%N$` argument and treat a `.*`
precision as that many bytes. A negative precision checks the whole
string. `sscanf`, `vsscanf`, and a call through a function pointer
check a positional `%N$` destination the same way. `%N$*` stores
nothing. `%p` stores one pointer. A scanset with a width stores
that many bytes plus a NUL. `%ms` and `%m[...]` copy a
NUL-terminated filc string. `%mc` copies an exact byte count.
A wide `%m`, a scanset with no width, and a `%s` without a width
still panic. `asprintf` and `vasprintf` check the format the same
way as `printf`, require a writable `char **`, and copy the glibc
buffer into a filc string. `canonicalize_file_name` does the same
for a path. `mkostemp`, `mkstemps`, and `mkostemps` check a writable
template. `getlogin_r`, `ttyname_r`, and `ptsname_r` check `buflen`
writable bytes. `execv`, `execvp`, `execve`, `execvpe`, `fexecve`,
and `execveat` check a terminated path and a NULL-terminated list
of terminated strings. `execl`, `execlp`, and `execle` check the
path and each string argument. A null `envp` is inherited. A null
`argv` panics. `system` checks a command string. A null command
asks whether a shell exists. `popen` checks the command and the
mode. `posix_spawn` and `posix_spawnp` check the path, `argv`, and
`envp`, and any pid, file-actions, or attributes pointer that is set. The tests are `tests/filc/`. They are not part of `make test`.

A direct call, or a call through a function pointer, to `fork`,
`vfork`, a socket call (`socket`, `bind`, `listen`, `accept`,
`connect`, `send`, `recv`, and the `msg` forms), or a directory call
(`opendir`, `readdir`, `closedir`, `scandir`, and the rest of that
family) panics with `filc: unchecked <name>` before glibc runs. Threads stay ordinary libc: the collector stops them, and
`tests/filc/gc_pause.c` and `gc_mt.c` use them. Any other library you
did not compile with `-filc` stays unchecked. An unchecked callee does
not publish a capability for a pointer it returns.
