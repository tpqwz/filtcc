/*
 * filc_rt.c - stage-1 runtime for TCC's optional -filc mode.
 *
 * Copyright (c) 2026 TPQWZ
 *
 * This file is part of Fil-TCC. It is free software; you can
 * redistribute it and/or modify it under the terms of the GNU
 * Lesser General Public License as published by the Free Software
 * Foundation; either version 2 of the License, or (at your option)
 * any later version. The license text is COPYING.
 *
 * The design follows Fil-C's published InvisiCaps model (Filip Pizlo,
 * https://fil-c.org/invisicaps). This file is not derived from the
 * Fil-C compiler, libpas, or musl sources.
 *
 * This is a subset of Fil-C's InvisiCaps model (fil-c.org/invisicaps):
 * every object has a "lower" (the payload address) and, lazily, an aux
 * array with one capability per 8 payload bytes. The user-visible pointer
 * stays a normal 64-bit address. Integer stores do not create or clear
 * capabilities. Freed heap objects are never reused (quarantine), so a
 * stale lower cannot alias a new allocation.
 *
 * Also in this runtime: a conservative heap GC (unreachable HEAP objects
 * are returned to the system; a reachable quarantined object stays so
 * use-after-free still panics), pointer stores that update the integer
 * and the capability under one lock, the collector's stop signal deferred
 * while that lock is held, setjmp anchors so longjmp drops abandoned
 * stack objects, and
 * standard-ABI entry points for indirect calls to the checked libc
 * subset (including strcpy, stpcpy, strncpy, stpncpy, strcat, strncat,
 * strnlen, strspn, strcspn, strpbrk, memcmp, memccpy, strndup, strtok,
 * strtok_r, strsep, bzero, and explicit_bzero). read, write, pread,
 * pwrite, fread, fwrite, and fgets check the buffer, then call libc.
 * readlink checks a terminated path and bufsiz writable bytes. A
 * bufsiz of 0 does not touch the buffer. readlinkat does the same
 * and passes the directory fd through. gethostname and
 * getdomainname check len writable bytes. A len of 0 does not
 * touch the buffer. confstr checks len writable bytes. A len of
 * 0 does not touch the buffer and may be a null pointer. uname
 * checks a writable struct utsname. sysinfo checks a writable
 * struct sysinfo. getrusage checks a writable struct rusage.
 * getrusage's sibling getrlimit checks a writable struct rlimit.
 * times checks a writable struct tms. A null buffer does not
 * touch memory and still returns the clock. gettimeofday checks
 * a timeval and a timezone when those pointers are set. A null
 * pointer skips that half. clock_gettime checks a timespec.
 * clock_getres does too, and a null resolution pointer is legal.
 * nanosleep reads a timespec and, when the remainder pointer is
 * set, writes one. setrlimit reads a struct rlimit. getitimer
 * writes a struct itimerval. setitimer reads the new value and,
 * when the old pointer is set, writes one. sched_getaffinity
 * checks cpusetsize writable bytes. sched_setaffinity checks that
 * many readable bytes. A size of 0 does not touch the mask.
 * sigpending writes a sigset_t. sigprocmask reads the new set and
 * writes the old set when those pointers are set. sigemptyset
 * and sigfillset write a sigset_t. sigaddset and sigdelset do
 * too. sigismember reads one. sigaltstack reads a stack_t and
 * writes one when those pointers are set. sched_getparam writes
 * a sched_param. sched_setparam reads one. sched_rr_get_interval
 * writes a timespec. clock_nanosleep reads a timespec and writes
 * the remainder when that pointer is set. pipe writes two ints.
 * poll checks nfds pollfd slots. A count of 0 does not touch the
 * array. statvfs checks a path and a struct statvfs. fstatvfs
 * checks the struct. getgroups checks size gid_t slots. A size
 * of 0 does not touch the list. select checks each fd_set and
 * the timeval when those pointers are set. unlink, rmdir, mkdir,
 * chdir, chmod, access, chown, and truncate check a path.
 * symlink and link check both paths. mkstemp, mkostemp, mkstemps,
 * and mkostemps check a writable template, including the terminator.
 * execv and execvp check a terminated path and a NULL-terminated
 * argv of terminated strings. execve, execvpe, and execveat do
 * the same and check envp when it is set. A null envp is inherited.
 * fexecve checks argv and envp the same way. A null argv panics.
 * execl and execlp check the path and each string argument. A null
 * argument ends that list. execle checks those strings and envp
 * when it is set. system checks a command string. A null command
 * asks whether a shell exists and does not read. popen checks the
 * command and the mode. posix_spawn and posix_spawnp check a path,
 * argv, and envp the same way as execve. A pid, file-actions, or
 * attributes pointer is checked when it is set.
 * readv and writev check each iovec buffer. waitpid
 * checks an int when the status pointer is set. getrandom checks
 * buflen writable bytes. openat, unlinkat, mkdirat, symlinkat,
 * linkat, renameat, fchmodat, and lchown check their paths.
 * mkdtemp checks a writable template and returns that buffer.
 * futimens and utimensat check two timespecs when that pointer
 * is set. fstatat checks a path and a struct stat. faccessat
 * and fchownat check a path. preadv and pwritev check each
 * iovec buffer. posix_memalign stores a filc pointer. getentropy
 * checks length writable bytes. sigaction checks the struct.
 * SIG_DFL and SIG_IGN are not functions. Any other handler must
 * be one. A saved action keeps that function capability.
 * pselect checks each fd_set, a timespec, and a sigset_t when
 * those pointers are set. ppoll checks nfds pollfd slots, a
 * timespec, and a sigset_t the same way. A count of 0 does not
 * touch the poll array.
 * fgetws checks n wchar_t. A negative n panics. A zero n is a
 * size-0 check. The return keeps the buffer capability.
 * getline and getdelim do too. A buffer that cannot hold the line is
 * replaced only when it is a filc heap object; libc never reallocs it.
 * fgetc, getc, and getchar return one int and do not write a buffer.
 * fgetwc, getwc, getwchar, fputwc, putwc, and putwchar pass one wide
 * character through and do not touch a caller buffer.
 * ungetwc pushes one wide character back and does not touch a caller buffer.
 * ungetc pushes one byte back and does not touch a caller buffer.
 * feof, ferror, clearerr, and fileno pass a FILE* through and do not
 * touch a caller buffer. fseek, ftell, and rewind do too.
 * fgetpos writes one fpos_t. fsetpos reads one.
 * fseeko and ftello pass a FILE* and an off_t through.
 * setvbuf writes size bytes of a caller buffer. A null buffer is
 * the system buffer and is not checked. A heap buffer stays reachable
 * until fclose or a later successful setvbuf or setbuf. A stack buffer
 * is checked at the call only. setbuf writes BUFSIZ bytes, or nothing
 * when its buffer is null.
 * remove and rename require a terminator in each path.
 * fflush_unlocked, fgetc_unlocked, getc_unlocked, getchar_unlocked,
 * fputc_unlocked, putc_unlocked, putchar_unlocked, clearerr_unlocked,
 * feof_unlocked, ferror_unlocked, and fileno_unlocked pass a FILE*
 * or one character through and do not touch a caller buffer.
 * fread_unlocked writes size*nmemb bytes. fwrite_unlocked reads them.
 * The product overflows as "out of bounds". The FILE* stays opaque.
 * flockfile, ftrylockfile, and funlockfile pass a FILE* through and
 * do not touch a caller buffer.
 * A kernel transfer does not clear capabilities. getenv and
 * secure_getenv cover the returned string and leave it writable.
 * __errno_location covers the thread errno int and publishes it.
 * setenv, unsetenv, and putenv check the caller's strings. open, fopen,
 * freopen, and fdopen check their path and mode strings. puts and fputs
 * check the string. fputws checks a wide string. FILE* stays an opaque libc pointer. fclose, fflush,
 * fputc, putchar, close, and lseek pass their integer or FILE* bits
 * through. printf checks the format string, each %s, and each %n.
 * sprintf refuses to write past its destination object. vprintf,
 * vfprintf, vdprintf, vsprintf, and vsnprintf do the same checks: va_start
 * remembers which frame owns the register save area, and the walk
 * takes pointer capabilities from that frame. An indirect printf
 * walks its call frame the same way. Direct printf, vprintf, and an
 * indirect printf check a positional %N$ argument. A .* precision
 * is a byte count, and a negative precision means the precision
 * was omitted. asprintf and vasprintf check the format the same
 * way, require a writable char **, and copy the glibc buffer into
 * a filc string of the returned length plus a NUL.
 * %ls is a wide
 * string: no precision means a wchar terminator inside the object,
 * and a precision counts wchar_t. wprintf, fwprintf, swprintf, and
 * their v forms check a wide format the same way. swprintf's bound
 * counts wchar_t. wcslen, wcscpy, wcscat, wcpcpy, and the n
 * forms check wchar_t elements. wcpcpy returns the written wide
 * NUL. wcpncpy returns the first written wide NUL, or dest+n when
 * it writes none. n == 0 does not read the source. The capability
 * stays the destination. wcslcpy and wcslcat return the wide
 * length they would have written. The source always needs a
 * terminator. n == 0 does not touch the destination. A nonzero n
 * checks n writable wchar_t. strlcpy and strlcat return the byte
 * length they would have written. The source always needs a
 * terminator. n == 0 does not touch the destination. A nonzero n
 * checks n writable bytes. Copied source bytes keep their
 * capabilities. A truncated NUL is an integer store. strchrnul
 * returns the match or the terminating NUL and keeps the source
 * capability. mempcpy returns dest+n and keeps the destination
 * capability. Copied bytes keep their capabilities. index is
 * strchr and rindex is strrchr. A hit keeps the source capability.
 * rindex reads through the terminating NUL. bcmp is memcmp.
 * bcopy is memmove with the source pointer first. Both check n
 * bytes. bcopy keeps capabilities in the copied range. ffs, ffsl,
 * and ffsll pass one integer through and do not touch a caller
 * buffer. strerror and strsignal cover strlen+1 of the libc
 * message and leave it read-only. strerror_r is the XSI function.
 * It checks n writable bytes, or nothing when n is 0. The symbol
 * is __xpg_strerror_r. strerror_l covers the message the same
 * way. The locale pointer is opaque, including LC_GLOBAL_LOCALE,
 * and is not checked. wmemcpy,
 * wmemmove, wmemset, and wmemcmp check a wchar count. Those copies
 * are integer fills and do not copy or clear capabilities. wcsdup
 * checks a wide terminator and returns a fresh heap copy of those
 * wchar_t. That copy does not
 * carry capabilities. wcsspn, wcscspn, and wcspbrk check both wide
 * strings. A wcspbrk hit keeps the source capability. wmemchr checks
 * n wchar_t and keeps the source capability on a hit. wcstok checks
 * the wide string and the delimiter set, writes the separator to NUL,
 * and stores the resume pointer with the source capability. mbstowcs and wcstombs check the
 * source terminator and the destination count. mbsrtowcs and
 * wcsrtombs do too, and store the updated source pointer with that
 * source object's capability, or NULL when the conversion finishes.
 * A null destination is the sizing call and does not update the
 * pointer. mbsnrtowcs and wcsnrtombs examine only the caller's byte
 * or wchar count. A terminator past that window is not required.
 * mbrtowc and mbrlen examine only the caller's byte count. A null
 * mbrtowc source is the reset and does not check a destination.
 * wcrtomb reserves MB_CUR_MAX bytes unless its destination is null.
 * mbsinit reads one mbstate_t. A null state is the initial state.
 * btowc and wctob pass one character code and do not touch a caller buffer.
 * towlower and towupper do too. WEOF passes through.
 * iswalnum through iswblank pass one wint_t through and do not touch
 * a caller buffer. WEOF returns 0. The _l forms pass that code and
 * an opaque locale. LC_GLOBAL_LOCALE uses the plain function.
 * wctype and wctrans require a terminator in the property name.
 * wctype_l and wctrans_l do too. The locale is opaque.
 * LC_GLOBAL_LOCALE uses the plain constructor, because glibc
 * dereferences that sentinel. The descriptor is opaque. wctype_t is
 * an integer. wctrans_t points into libc and is not a user object.
 * iswctype, towctrans, and their _l forms pass that descriptor
 * through. iswctype_l and towctrans_l accept LC_GLOBAL_LOCALE.
 * mblen and mbtowc examine only the caller's byte count. A null
 * source is the reset and does not check a destination. wctomb
 * reserves MB_CUR_MAX bytes unless its destination is null.
 * wcwidth passes one code. wcswidth reads at most n wchar_t and stops
 * at a wide NUL. wcscoll requires a terminator in both strings.
 * wcscasecmp does too. wcsncasecmp checks at most n wchar_t and
 * stops at a wide NUL. n == 0 does not read.
 * wcsxfrm requires one in the source and, when n is not zero, n
 * writable wchar_t in the destination. strcoll and strxfrm do the
 * same checks in bytes.
 * The updated pointer may be one past those bytes. wcstol and the other wide strto functions require a
 * terminator and store the end pointer with the source capability.
 * The wide _l forms do the same. The byte _l forms do the same.
 * The locale is opaque. LC_GLOBAL_LOCALE uses the plain function,
 * because glibc dereferences that sentinel. glibc renames the
 * integer _l forms to __isoc23_*_l, and those addresses are adapted too.
 * wcsftime requires a wide terminator in the format and reads the
 * whole struct tm. maxsize == 0 does not touch the destination.
 * wcsftime_l does the same. strftime and strftime_l do the same
 * checks in bytes. A %Z conversion checks tm_zone when that field
 * is set. A format that does not use %Z leaves the field alone.
 * strptime requires a terminator in the string and the format. An
 * empty format does not touch struct tm, so a null struct is legal.
 * Any other format requires the whole struct to be writable, because
 * a failed parse may already have written fields. The return is the
 * first unparsed byte and keeps the source capability, or null.
 * strptime_l does the same. LC_GLOBAL_LOCALE uses strptime.
 * gmtime_r and localtime_r read one time_t and write a struct tm.
 * A null struct is legal only for gmtime_r. asctime_r reads the
 * struct and ctime_r reads one time_t. Both store 26 bytes, including
 * when the result does not fit and the call returns null. The return
 * keeps that destination. On success, a non-null tm_zone is a
 * read-only string.
 * gmtime and localtime read one time_t and return one static struct
 * tm. That cover is writable and is sizeof(struct tm). asctime and
 * ctime return one static string. That cover is read-only and is
 * strlen+1, including a year that does not fit in 26 bytes. A null
 * struct is legal only for asctime. On success, a non-null tm_zone
 * is a read-only string.
 * mktime and timelocal read and write a whole struct tm, including
 * when they normalize a field. time writes one time_t when the
 * pointer is non-null. A null pointer only returns the current time.
 * timegm reads and writes a whole struct tm in UTC. On success, a
 * non-null tm_zone is a read-only string.
 * strtoimax, strtoumax, wcstoimax, and wcstoumax do the same.
 * mmap covers the returned mapping; munmap and mprotect must
 * name that whole object. qsort is a heapsort whose swaps go through
 * filc_memmove, so an array of pointers keeps its capabilities. The
 * comparator is called with a capability frame. bsearch checks the
 * key and the array, then libc searches; a hit keeps the array's
 * capability. Nested qsort or bsearch stops at eight frames.
 * strcasecmp, strncasecmp, strcasestr, and memmem check their inputs.
 * strcasecmp_l, strncasecmp_l, strcoll_l, and strxfrm_l do the same
 * checks as the forms without _l. wcscoll_l, wcsxfrm_l, wcscasecmp_l,
 * and wcsncasecmp_l do the same checks as the wide forms without _l.
 * The locale pointer is opaque and is not checked. LC_GLOBAL_LOCALE
 * uses the plain global-locale function, because glibc's *_l form
 * would dereference that sentinel. n == 0 does not read. strxfrm_l
 * and wcsxfrm_l with n == 0 do not touch dest.
 * A match keeps the haystack capability. stat, lstat, and fstat check
 * the path and the whole struct stat. strtol, strtoll, strtoul,
 * strtoull, strtof, strtod, and strtold require a terminator inside
 * the source object. The end pointer keeps that object's capability.
 * atoi, atol, atoll, and atof check the string the same way. getcwd
 * checks a caller buffer for a writable size bytes and keeps that
 * object's capability. A null buffer is the glibc extension: the
 * result is a filc heap object of size bytes, or of the path length
 * when size is 0, and the libc buffer is freed. realpath checks a
 * terminated path. A caller buffer must hold PATH_MAX writable bytes.
 * A null buffer is copied into a filc heap object of the path length
 * and the libc buffer is freed. canonicalize_file_name checks a
 * terminated path and copies the glibc path into a filc string.
 * getlogin_r, ttyname_r, and ptsname_r check buflen writable bytes.
 * A length of 0 does not touch the buffer. sscanf requires a
 * terminator in the source and the format. Each storing conversion
 * checks a writable destination of that conversion's size. %s and
 * scansets with no width store into the remaining destination and
 * panic if the field does not fit. %ls with a width stores that many
 * wchar_t plus a terminator. %lc stores one wchar_t. A positional
 * %N$ conversion checks that destination. %N$* stores nothing.
 * %p stores one pointer. A scanset with a width stores that many
 * bytes plus a NUL. %ms and %m[...] copy the allocated buffer into a
 * filc string, including the NUL. %mc copies that many raw bytes
 * and adds no NUL. %mls, %ml[, and %mlc do the same with wchar_t.
 * %n is stored and is not an assignment, so it does not hide a
 * later %m. A suppressed or non-s/c/[ %m still panics.
 * fscanf and
 * scanf check the format and each destination the same way. vsscanf,
 * vfscanf, and vscanf do too: va_start remembers which frame owns the
 * register save area, and the walk takes pointer capabilities from
 * that frame, so a wrapper can pass the va_list on. wscanf,
 * fwscanf, swscanf, and their v forms do the same checks. The
 * format is wide and is narrowed for the scan walk. swscanf and
 * vswscanf also require a wide terminator in the source. va_start covers the 176-byte register
 * save area and stores that capability. The overflow cursor is left
 * alone when a stack argument is already an object there; otherwise
 * it is a zero-size capability that the first stack va_arg grows to
 * that slot. dlopen, dlsym, dlclose, and dlerror check strings and
 * handles. A handle is a zero-size capability. dlsym accepts a null
 * or (void *)-1 sentinel. A function, or resolved IFUNC code in an
 * executable segment, can be called and cannot be read. Data is
 * limited to the symbol size inside its load segment and is read-only
 * when that segment is not writable. An address with no size and no
 * executable segment cannot be read or called. dlerror covers the
 * libc message and leaves it read-only. dlclose drops the handle
 * only after that mapping is gone. dlmopen checks the file name and
 * returns a handle the same way. dlvsym checks the symbol and the
 * version string. dladdr and dladdr1 require a writable Dl_info. The
 * path and the symbol name are read-only strings. The load base is
 * the load segment that contains it, read-only when that segment is
 * not writable. The symbol address is published like dlsym. An
 * Elf_Sym from dladdr1 is that table entry. A link map is zero-size.
 * Pointer
 * __atomic_load/store/exchange/compare_exchange
 * update the integer and the capability under the same lock; memory
 * order is ignored, and compare_exchange matches integer bits only.
 * Inline asm is still unchecked. Once a handler for an asynchronous
 * signal is installed, the lock blocks signals so that handler cannot
 * re-enter it; this is not a full signal model. Aux words are stored whole.
 * TCC object addresses can be odd, so the low bit is not a flag.
 * File-scope pointer initializers arrive as filc_init records. A later
 * cover may grow an object's size and never shrinks it. Code in this
 * file is compiled without -filc.
 */

#define _GNU_SOURCE
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <spawn.h>
#include <fcntl.h>
#include <stdint.h>
#include <inttypes.h>
#include <string.h>
#include <wchar.h>
#include <wctype.h>
#include <setjmp.h>
#include <dlfcn.h>
#include <link.h>
#include <signal.h>
#include <sched.h>
#include <poll.h>
#include <sys/statvfs.h>
#include <sys/select.h>
#include <sys/uio.h>
#include <sys/wait.h>
#include <sys/random.h>
#include <errno.h>
#include <ucontext.h>
#include <stdarg.h>
#include <sys/mman.h>
#include <strings.h>
#include <locale.h>
#include <time.h>
#include <sys/time.h>
#include <limits.h>
#include <sys/stat.h>
#include <sys/utsname.h>
#include <sys/sysinfo.h>
#include <sys/resource.h>
#include <sys/times.h>

/* glibc headers #define __attribute__ to empty when __has_attribute is 0.
 * tcc still parses attributes; bcheck.c and bt-log.c undef the same way. */
#ifdef __attribute__
# undef __attribute__
#endif


#include "filc_core.inc"
#include "filc_mem.inc"
#include "filc_wchar.inc"
#include "filc_time.inc"
#include "filc_string.inc"
#include "filc_frame.inc"
#include "filc_posix.inc"
#include "filc_dl.inc"
#include "filc_stdio.inc"
#include "filc_fmt.inc"
#include "filc_map.inc"
#include "filc_entry.inc"
#include "filc_adapt.inc"
#include "filc_gc.inc"
