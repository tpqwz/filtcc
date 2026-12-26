# Fil-TCC 0.3.1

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
sit inside that code. Release 0.3.1 has the compiler, a
freestanding link, a startup file, constructors, a small libc, a
small libdl, and a small libpthread compiled with `-filc`. The
libc covers C-locale `string.h`, number conversion through
`strtold` and the C-locale `strtod_l`, `strtof_l`, and `strtold_l`,
the file and format calls in `tests/filc/libc_stdio_ok.c`, the other
non-math C99 calls in `tests/filc/libc_c99_ok.c`, and the `math.h`,
`complex.h`, and `fenv.h` calls in `tests/filc/libc_math_ok.c`,
including domain and range `errno`. It also has the process and
descriptor calls in `tests/filc/libc_px_ok.c`, the socket calls in
`tests/filc/libc_sk_ok.c`, the directory calls in
`tests/filc/libc_dir_ok.c`, `sigsetjmp` in `tests/filc/libc_sj_ok.c`,
and `strnlen`, `strndup`, `stpcpy`, `stpncpy`, and `memccpy` in
`tests/filc/libc_sn_ok.c`. It also has `bzero`, `explicit_bzero`,
`bcopy`, `bcmp`, `index`, `rindex`, `mempcpy`, `strchrnul`, `strsep`,
`strlcpy`, `strlcat`, `wcsnlen`, `wcsdup`, `wcpcpy`, and `wcpncpy` in
`tests/filc/libc_bs_ok.c`, and the C-locale `strtol_l`, `strtoll_l`,
`strtoul_l`, `strtoull_l`, `wcstol_l`, `wcstoll_l`, `wcstoul_l`, and
`wcstoull_l` in `tests/filc/libc_stol_l_ok.c`. It also has `timelocal`,
`aligned_alloc`, `posix_memalign`, `execl`, `execlp`, `execle`, and
`strerror_r` in `tests/filc/libc_nx_ok.c`. It also has `getuid`,
`geteuid`, `getgid`, `getegid`, `setpgid`, `getpgrp`, `setsid`,
`getpgid`, `getsid`, `fsync`, `fdatasync`, `sync`, `fchown`,
`fchdir`, `alarm`, `nice`, `getpagesize`, `isatty`, `ttyname`,
`creat`, `dirfd`, `timespec_get`, `memrchr`, `swab`, `basename`,
and `dirname` in `tests/filc/libc_id_ok.c`. It also has `htons`,
`ntohs`, `htonl`, `ntohl`, `ctermid`, `syncfs`, `mktemp`,
`rawmemchr`, and `memfrob` in `tests/filc/libc_bo_ok.c`. It also
has `rand_r`, `srand48`, `lrand48`, `mrand48`, `drand48`,
`nrand48`, `jrand48`, `erand48`, `seed48`, `at_quick_exit`,
`quick_exit`, `on_exit`, `clearenv`, `strverscmp`, `reallocarray`,
`gettid`, `sched_yield`, `getpriority`, `setpriority`,
`timespec_getres`, `posix_fadvise`, `posix_fallocate`,
`copy_file_range`, `closefrom`, `lockf`, and `tempnam` in
`tests/filc/libc_rx_ok.c`. It also has `qsort_r`, `alphasort`,
`versionsort`, `scandirat`, `sysconf`, `pathconf`, and `fpathconf`
in `tests/filc/libc_qs_ok.c`. It also has `getopt`, `getopt_long`,
`err`, `errx`, `warn`, `warnx`, `verr`, `verrx`, `vwarn`, and
`vwarnx` in `tests/filc/libc_go_ok.c`. It also has `inet_pton` and
`inet_ntop` in `tests/filc/libc_in_ok.c`. It also has `inet_aton`,
`inet_ntoa`, and `inet_addr` in `tests/filc/libc_ia_ok.c`. It also
has `daemon` in `tests/filc/libc_dm_ok.c`. It also has `getauxval`
in `tests/filc/libc_ax_ok.c`. It also has `waitid` in
`tests/filc/libc_wi_ok.c`. Names outside those tests are still
missing. The destination remains programs, kernels, and
desktops compiled with `-filc`.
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
`strcmp`, `strncmp`, `strcpy`, `strncpy`, `strchr`, `strrchr`,
`strcat`, `strncat`, `strdup`, `memchr`, `strstr`, `strspn`,
`strcspn`, `strpbrk`, `strtok`, `strtok_r`, `strerror`, `strcoll`, `strxfrm`, `setlocale`, `localeconv`, `strtol`, `strtoul`, `strtoll`, `strtoull`, `atoi`, `atol`, `atoll`, `atof`, `strtod`, `strtof`, `strtold`, `strtod_l`, `strtof_l`, `strtold_l`, and `exit` when the
program does not define them. `lc_stdio.o` supplies the tested file
and format calls. `lc_rest.o` and `lc_c99.o` supply the other tested
non-math C99 calls. `lc_math.o` supplies the tested math, complex,
and fenv calls. `include/complex.h` is two floating fields because
this compiler rejects `_Complex`. A null `frexp` exponent panics
`null capability`. Ordinary `-filc` still uses the host libc, and
the host libm, for these names. `open`, `read`,
`close`, `lseek`, and `write` return the kernel result. A missing
file is `-2`. A negative result also sets `errno` to the positive
code. Success leaves `errno` alone. Each thread has its own
`errno`. A byte past that int aborts with size=1.
`tests/filc/libc_errno_ok.c` prints `ok`. Hosted `-filc` still
uses the host `errno`. `read` of 8 bytes from a 4-byte
object aborts with size=1. A path with no NUL aborts with size=1.
A null path panics `null capability`. `tests/filc/libc_io_ok.c`
creates a file, reads it back, and prints `hi`. `strcmp`,
`strncmp`, `strcpy`, `strncpy`, `strchr`, and `strrchr` walk one
byte at a time and do not set `errno`. `strncpy` stops at the
source NUL and pads the rest. `strcpy` does not accept overlap.
A pointer from `strchr` or `strrchr` keeps the source object, so
the byte before the match can be read. `strcmp` of a 4-byte
object with no NUL aborts with size=1. `strcpy` of `hello` into
a 4-byte object aborts with size=1. `strchr` for a missing
character in a 4-byte object with no NUL aborts with size=1. A
null `strcmp` argument panics `null capability`.
`tests/filc/libc_str_ok.c` prints `ok`. `strcat` and `strncat`
return the destination. `strncat` copies at most the given count,
writes a NUL, and a count of 0 does not read the source.
`strdup` returns a new object; freeing the source leaves the copy
intact. `strcat` of `hello` onto a 4-byte `ab` aborts with
size=1. `strdup` of a 4-byte object with no NUL aborts with
size=1. A null `strcat` destination panics `null capability`.
`tests/filc/libc_cat_ok.c` prints `ok`. `memchr` with a count
of 0 does not read, including a null pointer. An empty `strstr`
needle returns the haystack. `strspn` and `strcspn` return a
length. A pointer from `memchr`, `strstr`, or `strpbrk` keeps
the source object. `memchr` of 8 bytes in a 4-byte object aborts
with size=1. `strstr` and `strspn` of a 4-byte object with no
NUL abort with size=1. An unterminated accept set aborts with
size=1. A null `strstr` haystack panics `null capability`.
`tests/filc/libc_span_ok.c` prints `ok`. `strtok` keeps one
static position. A null string continues there, and the first
such call returns null. Leading delimiters are skipped. The
separator is overwritten with a NUL. A later token keeps the
whole string, so the byte before it can be read. A new string
replaces the saved one. A 4-byte string with no NUL aborts with
size=1. An unterminated delimiter aborts with size=1. A null
delimiter panics `null capability`. A string literal panics
`write to read-only`. `tests/filc/libc_tok_ok.c` prints `ok`.
`strtok_r` takes the caller's save pointer, so two splits stay
independent of each other and of `strtok`. The save slot is one
pointer. A 4-byte slot aborts with size=8. A null save pointer
panics `null capability`. `tests/filc/libc_tokr_ok.c` prints `ok`.
`strerror` returns the English message for codes 0 through 133.
Codes 41 and 58 have no message. A negative code, those two holes,
and any code above 133 are written as `Unknown error N` into one
32-byte buffer. A later unknown code replaces that text, in every
thread. A known message stays as it was. Writing a known message
panics `write to read-only`. One byte past the NUL of `Success`
aborts with size=1. One byte past the unknown buffer aborts with
size=1. `strerror` leaves `errno` alone.
`tests/filc/libc_strerror_ok.c` prints `ok`. Hosted `-filc` still
uses the host `strerror`.
`strcoll` compares unsigned bytes, the same order as `strcmp`.
The locale stays C. A 4-byte string with no NUL aborts with
size=1. The same missing NUL in the second string aborts with
size=1. A null argument panics `null capability`. `strcoll` leaves
`errno` alone. `tests/filc/libc_strcoll_ok.c` prints `ok`. Hosted
`-filc` still uses the host `strcoll`.
`strxfrm` copies the string. A count of 0 does not touch the
destination, so a null destination is allowed. A count above the
length writes the NUL and stops. A shorter count copies that many
bytes and no NUL. A 4-byte source with no NUL aborts with size=1
even when the count is 0. A 1-byte destination with a count of 2
aborts with size=1. A write into a literal panics `write to
read-only`. A null source panics `null capability`. `strxfrm`
leaves `errno` alone. `tests/filc/libc_strxfrm_ok.c` prints `ok`.
Hosted `-filc` still uses the host `strxfrm`.
`setlocale` keeps the C locale. `"C"` and `"POSIX"` select it.
A null name returns the current name. Every category shares that
name, and the startup name is `"C"`. Any other name, including
`""` and `"C.UTF-8"`, returns null, sets `errno` to `EINVAL`, and
leaves the name as it was. A category outside 0 through 12 does
the same and does not read the name. The returned name is
read-only. A write panics `write to read-only`. One byte past the
NUL of `"C"` aborts with size=1. A one-byte `"C"` with no NUL
aborts with size=1. `tests/filc/libc_setlocale_ok.c` prints `ok`.
Hosted `-filc` still uses the host `setlocale`.
`localeconv` returns the C locale's `struct lconv`. The decimal
point is `"."`. The other strings are empty. The numeric fields
are `CHAR_MAX` (127 here). Selecting `"POSIX"` leaves those values
in place, and `errno` stays as it was. The struct is 96 bytes and
read-only. A store panics `write to read-only`. One byte past the
struct aborts with size=1. The decimal point is 2 bytes. One byte
past its NUL aborts with size=1. The empty strings share a 1-byte
object. One byte past that NUL aborts with size=1.
`tests/filc/libc_localeconv_ok.c` prints `ok`. Hosted `-filc` calls
the host `localeconv`. A read of that result panics `null capability`.
`strtol` accepts bases 0 and 2 through 36. It skips spaces,
tabs, and the other C whitespace, then an optional sign. Base 0
reads `0x` as hexadecimal when a hex digit follows, and a leading
`0` as octal. Otherwise base 0 is decimal. A `0x` that is not
followed by a hex digit leaves the end on the `x` and the value
`0`. No conversion returns `0`, leaves `errno` alone, and stores
the original start in the end pointer. An unsupported base
returns `0`, sets `errno` to `EINVAL`, and does not write the end
pointer. Overflow sets `errno` to `ERANGE`, returns `LONG_MAX` or
`LONG_MIN`, and still consumes the digits. The end pointer keeps
the source object, so the byte before it can be read. A 4-byte
end slot aborts with size=8. A 4-byte subject with no NUL aborts
with size=1. A null subject panics `null capability`.
`tests/filc/libc_strtol_ok.c` prints `ok`. Hosted `-filc` still
uses the host `strtol`.
`strtoul` accepts bases 0 and 2 through 36. It skips the same
whitespace and an optional sign. Base 0 and base 16 follow the
same `0x` rule. A minus sign wraps after a conversion that fits,
so `"-1"` is `ULONG_MAX` and `"-0"` is `0`. Overflow sets `errno`
to `ERANGE` and returns `ULONG_MAX` for either sign.
`"-18446744073709551616"` is that overflow. No conversion returns
`0`, leaves `errno` alone, and stores the original start. An
unsupported base returns `0`, sets `errno` to `EINVAL`, and does
not write the end pointer. The end pointer keeps the source
object. A 4-byte end slot aborts with size=8. A 4-byte subject
with no NUL aborts with size=1. A null subject panics `null
capability`. `tests/filc/libc_strtoul_ok.c` prints `ok`. Hosted
`-filc` still uses the host `strtoul`.
`strtoll` accepts bases 0 and 2 through 36. The subject rules
match `strtol`. On this host `long long` is 64 bits, so the range
matches `long`. Overflow sets `errno` to `ERANGE` and returns
`LLONG_MAX` or `LLONG_MIN`. The exact minimum succeeds. An
unsupported base returns `0`, sets `errno` to `EINVAL`, and does
not write the end pointer. The end pointer keeps the source
object. A 4-byte end slot aborts with size=8. A 4-byte subject
with no NUL aborts with size=1. A null subject panics `null
capability`. `tests/filc/libc_strtoll_ok.c` prints `ok`. Hosted
`-filc` still uses the host `strtoll`.
`strtoull` accepts bases 0 and 2 through 36. The subject rules
match `strtoul`. On this host `unsigned long long` is 64 bits, so
the range matches `unsigned long`. A minus sign wraps after a
conversion that fits, so `"-1"` is `ULLONG_MAX`. Overflow sets
`errno` to `ERANGE` and returns `ULLONG_MAX` for either sign.
`"-18446744073709551616"` is that overflow. An unsupported base
returns `0`, sets `errno` to `EINVAL`, and does not write the end
pointer. The end pointer keeps the source object. A 4-byte end
slot aborts with size=8. A 4-byte subject with no NUL aborts with
size=1. A null subject panics `null capability`.
`tests/filc/libc_strtoull_ok.c` prints `ok`. Hosted `-filc` still
uses the host `strtoull`.
`atoi` converts a base-10 subject to `int`. It skips the same
whitespace and an optional sign. There is no end pointer. A value
that fits in `long` keeps the low 32 bits, so `2147483648` is
`INT_MIN` and `errno` stays as it was. Overflow of `long` sets
`errno` to `ERANGE`. A positive overflow returns `-1`. A negative
overflow returns `0`. No conversion returns `0` and leaves
`errno` alone. A 4-byte subject with no NUL aborts with size=1.
A null subject panics `null capability`.
`tests/filc/libc_atoi_ok.c` prints `ok`. Hosted `-filc` still
uses the host `atoi`.
`atol` converts a base-10 subject to `long`. It skips the same
whitespace and an optional sign. There is no end pointer. The
range matches `strtol` in base 10, so `2147483648` stays that
value. Overflow sets `errno` to `ERANGE` and returns `LONG_MAX`
or `LONG_MIN`. The exact minimum succeeds. No conversion returns
`0` and leaves `errno` alone. A 4-byte subject with no NUL aborts
with size=1. A null subject panics `null capability`.
`tests/filc/libc_atol_ok.c` prints `ok`. Hosted `-filc` still
uses the host `atol`.
`atoll` converts a base-10 subject to `long long`. It skips the
same whitespace and an optional sign. There is no end pointer.
On this host `long long` is 64 bits, so the range matches
`long`. Overflow sets `errno` to `ERANGE` and returns `LLONG_MAX`
or `LLONG_MIN`. The exact minimum succeeds. No conversion returns
`0` and leaves `errno` alone. A 4-byte subject with no NUL aborts
with size=1. A null subject panics `null capability`.
`tests/filc/libc_atoll_ok.c` prints `ok`. Hosted `-filc` still
uses the host `atoll`.
`atof` converts a decimal or hex subject to `double`. It skips the
same whitespace and an optional sign. There is no end pointer. The
body walks the subject itself and does not call `strtod`. `inf` and
`nan` are recognized. Overflow and an inexact underflow set `errno`
to `ERANGE`. An exact zero keeps its sign and leaves `errno` alone.
No conversion returns `+0` and leaves `errno` alone. A 4-byte subject
with no NUL aborts with size=1. A null subject panics
`null capability`. `tests/filc/libc_atof_ok.c` prints `ok`.
Hosted `-filc` still uses the host `atof`.
`strtod` uses the same conversion as `atof` and stores the first
unconsumed character in `*end`. The body does not call `atof`.
No conversion stores the original pointer, even after skipped
whitespace or a sign. A null `end` skips the store. Overflow and
an inexact underflow set `errno` to `ERANGE`. An exact zero keeps
its sign and leaves `errno` alone. No conversion returns `+0` and
leaves `errno` alone. A 4-byte subject with no NUL aborts with
size=1. A 4-byte end slot aborts with size=8. A null subject
panics `null capability`. `tests/filc/libc_strtod_ok.c` prints
`ok`. Hosted `-filc` still uses the host `strtod`.
`strtof` uses the same conversion as `strtod` and returns `float`.
It stores the first unconsumed character in `*end`. The body does
not call `strtod`. The value rounds from long double. A NaN payload
keeps its low 22 bits. Overflow and an inexact underflow set
`errno` to `ERANGE`. An exact zero keeps its sign and leaves
`errno` alone. No conversion stores the original pointer and
returns `+0`. A 4-byte subject with no NUL aborts with size=1.
A 4-byte end slot aborts with size=8. A null subject panics
`null capability`. `tests/filc/libc_strtof_ok.c` prints `ok`.
Hosted `-filc` still uses the host `strtof`.
`strtold` uses the same conversion as `strtod` and returns
`long double`. It stores the first unconsumed character in `*end`.
The body does not call `strtod`. The 80-bit payload keeps digits a
`double` rounds away, so `9007199254740993` stays that integer. A
NaN payload keeps its low 62 bits. Overflow and an inexact
underflow set `errno` to `ERANGE`. A value that is tiny after
rounding at full precision sets `errno` to `ERANGE` even when the
stored result is the minimum normal. A carry out at that precision
leaves `errno` alone, as does an exact subnormal. An exact zero
keeps its sign and leaves `errno` alone. No conversion stores the original pointer and
returns `+0`. A 4-byte subject with no NUL aborts with size=1. A
4-byte end slot aborts with size=8. A null subject panics
`null capability`. `tests/filc/libc_strtold_ok.c` prints `ok`.
Hosted `-filc` still uses the host `strtold`.
`strtod_l`, `strtof_l`, and `strtold_l` convert like those plain
functions. The locale pointer is not read, so a null locale and the
global-locale sentinel both use the C conversion. A 4-byte subject
with no NUL aborts with size=1. A 4-byte end slot aborts with
size=8. A null subject panics `null capability`.
`tests/filc/libc_strtold_l_ok.c` prints `ok`. Hosted `-filc` still
uses the host `strtold_l`.
The checks are inside the libc bodies. The runtime's own `open`, `read`, `close`,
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
| Fil-TCC | 0.3.1, git tag `v0.3.1` |
| TinyCC base | 0.9.28rc |
| Base commit | [`e23dabed154a8495f3ac1ff3cc9d04fa1c207893`](https://github.com/TinyCC/tinycc/commit/e23dabed154a8495f3ac1ff3cc9d04fa1c207893) (mob, 2026-10-16) |

`tcc -dumpversion` prints `0.9.28rc`. `tcc -v` also prints
`fil-tcc 0.3.1`. The base version is `VERSION` and, after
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
A `%s` without a width, a scanset with no width, and a wide
`%m` store into the destination, or into a filc object for `%m`,
and panic if the field does not fit. `asprintf` and `vasprintf`
check the format the same way as `printf`, require a writable
`char **`, and copy the glibc buffer into a filc string. `canonicalize_file_name` does the same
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

`fork`, `vfork`, the socket calls, and the directory calls are ordinary
checked calls. Under `-filc -nostdlib` they use the freestanding
bodies. `vfork` does not push a call frame: the parent stays inside
the syscall until the child exits. Hosted `-filc` still calls the host
libc for those names. Threads stay ordinary libc: the collector stops them, and
`tests/filc/gc_pause.c` and `gc_mt.c` use them. Any other library you
did not compile with `-filc` stays unchecked. An unchecked callee does
not publish a capability for a pointer it returns.
