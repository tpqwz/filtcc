/* filc_host.c - symbols the runtime names when -filc -nostdlib
 * does not link host libc. A program compiled that way can define
 * malloc. The bodies here are only enough for the runtime's own
 * startup: one thread, no dynamic linker, panic text on fd 2.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 */
#include <stdarg.h>

long filc_syscall(long n, long a, long b, long c, long d, long e, long f);

int stderr, stdin, stdout;

__attribute__((weak)) void *memcpy(void *d, const void *s, unsigned long n)
{
    unsigned char *dd = d;
    const unsigned char *ss = s;
    unsigned long i;
    for (i = 0; i < n; i++)
        dd[i] = ss[i];
    return d;
}

__attribute__((weak)) void *memmove(void *d, const void *s, unsigned long n)
{
    unsigned char *dd = d;
    const unsigned char *ss = s;
    unsigned long i;
    if (dd == ss || n == 0)
        return d;
    if (dd < ss) {
        for (i = 0; i < n; i++)
            dd[i] = ss[i];
    } else {
        for (i = n; i > 0; i--)
            dd[i - 1] = ss[i - 1];
    }
    return d;
}

__attribute__((weak)) void *memset(void *d, int c, unsigned long n)
{
    unsigned char *dd = d;
    unsigned long i;
    for (i = 0; i < n; i++)
        dd[i] = (unsigned char)c;
    return d;
}

__attribute__((weak)) int memcmp(const void *a, const void *b, unsigned long n)
{
    const unsigned char *aa = a, *bb = b;
    unsigned long i;
    for (i = 0; i < n; i++) {
        if (aa[i] != bb[i])
            return (int)aa[i] - (int)bb[i];
    }
    return 0;
}

__attribute__((weak)) unsigned long strlen(const char *s)
{
    unsigned long n = 0;
    if (!s)
        return 0;
    while (s[n])
        n++;
    return n;
}

static void host_write(const char *s, unsigned long n)
{
    filc_syscall(1, 2, (long)s, (long)n, 0, 0, 0);
}

static void host_puts(const char *s)
{
    host_write(s, strlen(s));
}

static void host_hex(unsigned long v)
{
    char buf[18];
    int i;
    buf[0] = '0';
    buf[1] = 'x';
    for (i = 15; i >= 0; i--) {
        buf[2 + (15 - i)] = "0123456789abcdef"[(v >> (i * 4)) & 0xf];
    }
    host_write(buf, 18);
}

static void host_dec(unsigned long v)
{
    char buf[32];
    int i = 32;
    if (v == 0) {
        host_write("0", 1);
        return;
    }
    while (v) {
        buf[--i] = '0' + (v % 10);
        v /= 10;
    }
    host_write(buf + i, (unsigned long)(32 - i));
}

int fprintf(void *fp, const char *fmt, ...)
{
    va_list ap;
    (void)fp;
    va_start(ap, fmt);
    while (fmt && *fmt) {
        if (*fmt != '%') {
            host_write(fmt, 1);
            fmt++;
            continue;
        }
        fmt++;
        if (*fmt == 's') {
            const char *s = va_arg(ap, const char *);
            host_puts(s ? s : "(null)");
        } else if (*fmt == 'p') {
            host_hex((unsigned long)va_arg(ap, void *));
        } else if (*fmt == 'z') {
            fmt++;
            if (*fmt == 'u')
                host_dec(va_arg(ap, unsigned long));
        } else if (*fmt == 'd') {
            host_dec((unsigned long)va_arg(ap, int));
        } else if (*fmt == '%') {
            host_write("%", 1);
        }
        if (*fmt)
            fmt++;
    }
    va_end(ap);
    return 0;
}

int fflush(void *fp)
{
    (void)fp;
    return 0;
}

void abort(void)
{
    filc_syscall(231, 134, 0, 0, 0, 0, 0);
    for (;;)
        ;
}

__attribute__((weak)) void exit(int code)
{
    filc_syscall(231, code, 0, 0, 0, 0, 0);
    for (;;)
        ;
}

int pthread_once(volatile int *once, void (*fn)(void))
{
    if (!once || *once)
        return 0;
    *once = 1;
    if (fn)
        fn();
    return 0;
}

static int host_depth;

int pthread_mutex_lock(void *m)
{
    (void)m;
    host_depth++;
    return 0;
}

int pthread_mutex_unlock(void *m)
{
    (void)m;
    if (host_depth)
        host_depth--;
    return 0;
}

int pthread_mutex_init(void *m, const void *a)
{
    (void)m;
    (void)a;
    return 0;
}

int pthread_mutexattr_init(void *a)
{
    (void)a;
    return 0;
}

int pthread_mutexattr_settype(void *a, int type)
{
    (void)a;
    (void)type;
    return 0;
}

int pthread_mutexattr_destroy(void *a)
{
    (void)a;
    return 0;
}

int pthread_sigmask(int how, const void *set, void *old)
{
    (void)how;
    (void)set;
    (void)old;
    return 0;
}

unsigned long pthread_self(void)
{
    return 1;
}

int pthread_getattr_np(unsigned long thread, void *attr)
{
    (void)thread;
    (void)attr;
    return -1;
}

int sigemptyset(void *set)
{
    (void)set;
    return 0;
}

int sigfillset(void *set)
{
    (void)set;
    return 0;
}

int sigdelset(void *set, int sig)
{
    (void)set;
    (void)sig;
    return 0;
}

int sigaddset(void *set, int sig)
{
    (void)set;
    (void)sig;
    return 0;
}

int sigaction(int sig, const void *act, void *old)
{
    (void)sig;
    (void)act;
    (void)old;
    return -1;
}

void *dlsym(void *handle, const char *name)
{
    (void)handle;
    (void)name;
    return 0;
}

long __ctype_get_mb_cur_max(void) { return 0; }
long __isoc23_strtoimax(void) { return 0; }
long __isoc23_strtol(void) { return 0; }
long __isoc23_strtol_l(void) { return 0; }
long __isoc23_strtoll(void) { return 0; }
long __isoc23_strtoll_l(void) { return 0; }
long __isoc23_strtoul(void) { return 0; }
long __isoc23_strtoul_l(void) { return 0; }
long __isoc23_strtoull(void) { return 0; }
long __isoc23_strtoull_l(void) { return 0; }
long __isoc23_strtoumax(void) { return 0; }
long __isoc23_vfscanf(void) { return 0; }
long __isoc23_vfwscanf(void) { return 0; }
long __isoc23_vscanf(void) { return 0; }
long __isoc23_vsscanf(void) { return 0; }
long __isoc23_vswscanf(void) { return 0; }
long __isoc23_vwscanf(void) { return 0; }
long __isoc23_wcstoimax(void) { return 0; }
long __isoc23_wcstol(void) { return 0; }
long __isoc23_wcstol_l(void) { return 0; }
long __isoc23_wcstoll(void) { return 0; }
long __isoc23_wcstoll_l(void) { return 0; }
long __isoc23_wcstoul(void) { return 0; }
long __isoc23_wcstoul_l(void) { return 0; }
long __isoc23_wcstoull(void) { return 0; }
long __isoc23_wcstoull_l(void) { return 0; }
long __isoc23_wcstoumax(void) { return 0; }
long __libc_current_sigrtmin(void) { return 0; }
long __xpg_strerror_r(void) { return 0; }
long _setjmp(void) { return 0; }
long access(void) { return 0; }
long asctime(void) { return 0; }
long asctime_r(void) { return 0; }
long atof(void) { return 0; }
long atoi(void) { return 0; }
long atol(void) { return 0; }
long atoll(void) { return 0; }
long bsearch(void) { return 0; }
long btowc(void) { return 0; }
long canonicalize_file_name(void) { return 0; }
long chdir(void) { return 0; }
long chmod(void) { return 0; }
long chown(void) { return 0; }
long clearerr(void) { return 0; }
long clearerr_unlocked(void) { return 0; }
long clock_getres(void) { return 0; }
long clock_gettime(void) { return 0; }
long clock_nanosleep(void) { return 0; }
long close(void) { return 0; }
long confstr(void) { return 0; }
long ctime(void) { return 0; }
long ctime_r(void) { return 0; }
long dl_iterate_phdr(void) { return 0; }
long dladdr(void) { return 0; }
long dladdr1(void) { return 0; }
long dlclose(void) { return 0; }
long dlerror(void) { return 0; }
long dlinfo(void) { return 0; }
long dlmopen(void) { return 0; }
long dlopen(void) { return 0; }
long dlvsym(void) { return 0; }
long execv(void) { return 0; }
long execve(void) { return 0; }
long execveat(void) { return 0; }
long execvp(void) { return 0; }
long execvpe(void) { return 0; }
long faccessat(void) { return 0; }
long fchmodat(void) { return 0; }
long fchownat(void) { return 0; }
long fclose(void) { return 0; }
long fdopen(void) { return 0; }
long feof(void) { return 0; }
long feof_unlocked(void) { return 0; }
long ferror(void) { return 0; }
long ferror_unlocked(void) { return 0; }
long fexecve(void) { return 0; }
long fflush_unlocked(void) { return 0; }
long ffs(void) { return 0; }
long ffsl(void) { return 0; }
long ffsll(void) { return 0; }
long fgetc(void) { return 0; }
long fgetc_unlocked(void) { return 0; }
long fgetpos(void) { return 0; }
long fgets(void) { return 0; }
long fgetwc(void) { return 0; }
long fgetws(void) { return 0; }
long fileno(void) { return 0; }
long fileno_unlocked(void) { return 0; }
long flockfile(void) { return 0; }
long fopen(void) { return 0; }
long fputc(void) { return 0; }
long fputc_unlocked(void) { return 0; }
long fputs(void) { return 0; }
long fputwc(void) { return 0; }
long fputws(void) { return 0; }
long fread(void) { return 0; }
long fread_unlocked(void) { return 0; }
long freopen(void) { return 0; }
long fseek(void) { return 0; }
long fseeko(void) { return 0; }
long fsetpos(void) { return 0; }
long fstat(void) { return 0; }
long fstatat(void) { return 0; }
long fstatvfs(void) { return 0; }
long ftell(void) { return 0; }
long ftello(void) { return 0; }
long ftrylockfile(void) { return 0; }
long funlockfile(void) { return 0; }
long futimens(void) { return 0; }
long fwrite(void) { return 0; }
long fwrite_unlocked(void) { return 0; }
long getchar(void) { return 0; }
long getchar_unlocked(void) { return 0; }
long getcwd(void) { return 0; }
long getdelim(void) { return 0; }
long getdomainname(void) { return 0; }
long getentropy(void) { return 0; }
long getenv(void) { return 0; }
long getgroups(void) { return 0; }
long gethostname(void) { return 0; }
long getitimer(void) { return 0; }
long getlogin_r(void) { return 0; }
long getrandom(void) { return 0; }
long getrlimit(void) { return 0; }
long getrusage(void) { return 0; }
long gettimeofday(void) { return 0; }
long getwchar(void) { return 0; }
long gmtime(void) { return 0; }
long gmtime_r(void) { return 0; }
long iswalnum(void) { return 0; }
long iswalnum_l(void) { return 0; }
long iswalpha(void) { return 0; }
long iswalpha_l(void) { return 0; }
long iswblank(void) { return 0; }
long iswblank_l(void) { return 0; }
long iswcntrl(void) { return 0; }
long iswcntrl_l(void) { return 0; }
long iswctype(void) { return 0; }
long iswctype_l(void) { return 0; }
long iswdigit(void) { return 0; }
long iswdigit_l(void) { return 0; }
long iswgraph(void) { return 0; }
long iswgraph_l(void) { return 0; }
long iswlower(void) { return 0; }
long iswlower_l(void) { return 0; }
long iswprint(void) { return 0; }
long iswprint_l(void) { return 0; }
long iswpunct(void) { return 0; }
long iswpunct_l(void) { return 0; }
long iswspace(void) { return 0; }
long iswspace_l(void) { return 0; }
long iswupper(void) { return 0; }
long iswupper_l(void) { return 0; }
long iswxdigit(void) { return 0; }
long iswxdigit_l(void) { return 0; }
long lchown(void) { return 0; }
long link(void) { return 0; }
long linkat(void) { return 0; }
long localtime(void) { return 0; }
long localtime_r(void) { return 0; }
long lseek(void) { return 0; }
long lstat(void) { return 0; }
long mblen(void) { return 0; }
long mbrlen(void) { return 0; }
long mbrtowc(void) { return 0; }
long mbsinit(void) { return 0; }
long mbsnrtowcs(void) { return 0; }
long mbsrtowcs(void) { return 0; }
long mbstowcs(void) { return 0; }
long mbtowc(void) { return 0; }
long memmem(void) { return 0; }
long mkdir(void) { return 0; }
long mkdirat(void) { return 0; }
long mkdtemp(void) { return 0; }
long mkostemp(void) { return 0; }
long mkostemps(void) { return 0; }
long mkstemp(void) { return 0; }
long mkstemps(void) { return 0; }
long mktime(void) { return 0; }
long mmap(void) { return 0; }
long mprotect(void) { return 0; }
long munmap(void) { return 0; }
long nanosleep(void) { return 0; }
long open(void) { return 0; }
long openat(void) { return 0; }
long perror(void) { return 0; }
long pipe(void) { return 0; }
long poll(void) { return 0; }
long popen(void) { return 0; }
long posix_spawn(void) { return 0; }
long posix_spawnp(void) { return 0; }
long ppoll(void) { return 0; }
long pread(void) { return 0; }
long preadv(void) { return 0; }
long pselect(void) { return 0; }
long pthread_attr_destroy(void) { return 0; }
long pthread_attr_getstack(void) { return 0; }
long pthread_kill(void) { return 0; }
long ptsname_r(void) { return 0; }
long putchar(void) { return 0; }
long putchar_unlocked(void) { return 0; }
long putenv(void) { return 0; }
long puts(void) { return 0; }
long putwchar(void) { return 0; }
long pwrite(void) { return 0; }
long pwritev(void) { return 0; }
long qsort(void) { return 0; }
long read(void) { return 0; }
long readlink(void) { return 0; }
long readlinkat(void) { return 0; }
long readv(void) { return 0; }
long realpath(void) { return 0; }
long remove(void) { return 0; }
long rename(void) { return 0; }
long renameat(void) { return 0; }
long rewind(void) { return 0; }
long rmdir(void) { return 0; }
long sched_getaffinity(void) { return 0; }
long sched_getparam(void) { return 0; }
long sched_rr_get_interval(void) { return 0; }
long sched_setaffinity(void) { return 0; }
long sched_setparam(void) { return 0; }
long secure_getenv(void) { return 0; }
long select(void) { return 0; }
long setbuf(void) { return 0; }
long setenv(void) { return 0; }
long setitimer(void) { return 0; }
long setrlimit(void) { return 0; }
long setvbuf(void) { return 0; }
long sigaltstack(void) { return 0; }
long sigismember(void) { return 0; }
long sigpending(void) { return 0; }
long sigprocmask(void) { return 0; }
long snprintf(void) { return 0; }
long stat(void) { return 0; }
long statvfs(void) { return 0; }
long strcasecmp(void) { return 0; }
long strcasecmp_l(void) { return 0; }
long strcasestr(void) { return 0; }
long strcoll(void) { return 0; }
long strcoll_l(void) { return 0; }
long strerror(void) { return 0; }
long strerror_l(void) { return 0; }
long strftime(void) { return 0; }
long strftime_l(void) { return 0; }
long strncasecmp(void) { return 0; }
long strncasecmp_l(void) { return 0; }
long strptime(void) { return 0; }
long strptime_l(void) { return 0; }
long strsignal(void) { return 0; }
long strtod(void) { return 0; }
long strtod_l(void) { return 0; }
long strtof(void) { return 0; }
long strtof_l(void) { return 0; }
long strtold(void) { return 0; }
long strtold_l(void) { return 0; }
long strxfrm(void) { return 0; }
long strxfrm_l(void) { return 0; }
long symlink(void) { return 0; }
long symlinkat(void) { return 0; }
long sysinfo(void) { return 0; }
long system(void) { return 0; }
long time(void) { return 0; }
long timegm(void) { return 0; }
long times(void) { return 0; }
long towctrans(void) { return 0; }
long towctrans_l(void) { return 0; }
long towlower(void) { return 0; }
long towlower_l(void) { return 0; }
long towupper(void) { return 0; }
long towupper_l(void) { return 0; }
long truncate(void) { return 0; }
long ttyname_r(void) { return 0; }
long uname(void) { return 0; }
long ungetc(void) { return 0; }
long ungetwc(void) { return 0; }
long unlink(void) { return 0; }
long unlinkat(void) { return 0; }
long unsetenv(void) { return 0; }
long utimensat(void) { return 0; }
long vasprintf(void) { return 0; }
long vdprintf(void) { return 0; }
long vfprintf(void) { return 0; }
long vfwprintf(void) { return 0; }
long vprintf(void) { return 0; }
long vsnprintf(void) { return 0; }
long vswprintf(void) { return 0; }
long vwprintf(void) { return 0; }
long waitpid(void) { return 0; }
long wcrtomb(void) { return 0; }
long wcscasecmp(void) { return 0; }
long wcscasecmp_l(void) { return 0; }
long wcscoll(void) { return 0; }
long wcscoll_l(void) { return 0; }
long wcsftime(void) { return 0; }
long wcsftime_l(void) { return 0; }
long wcslcat(void) { return 0; }
long wcslcpy(void) { return 0; }
long wcsncasecmp(void) { return 0; }
long wcsncasecmp_l(void) { return 0; }
long wcsnrtombs(void) { return 0; }
long wcsrtombs(void) { return 0; }
long wcstod(void) { return 0; }
long wcstod_l(void) { return 0; }
long wcstof(void) { return 0; }
long wcstof_l(void) { return 0; }
long wcstold(void) { return 0; }
long wcstold_l(void) { return 0; }
long wcstombs(void) { return 0; }
long wcswidth(void) { return 0; }
long wcsxfrm(void) { return 0; }
long wcsxfrm_l(void) { return 0; }
long wctob(void) { return 0; }
long wctomb(void) { return 0; }
long wctrans(void) { return 0; }
long wctrans_l(void) { return 0; }
long wctype(void) { return 0; }
long wctype_l(void) { return 0; }
long wcwidth(void) { return 0; }
long wmemcmp(void) { return 0; }
long wmemcpy(void) { return 0; }
long wmemmove(void) { return 0; }
long wmemset(void) { return 0; }
__attribute__((weak)) long write(int fd, const void *buf, unsigned long n)
{
    return filc_syscall(1, fd, (long)buf, (long)n, 0, 0, 0);
}
long writev(void) { return 0; }
