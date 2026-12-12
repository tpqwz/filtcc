/* filc_libc.c - a small libc compiled with -filc.
 *
 * One -DFILC_LIBC_<name> per object, so a program that defines malloc
 * does not also take this strlen. The checks are the ordinary -filc
 * loads and stores. This is not a full libc.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 */
#ifdef FILC_LIBC_strlen
unsigned long strlen(const char *s)
{
    unsigned long n = 0;
    while (s[n])
        n++;
    return n;
}
#endif

#ifdef FILC_LIBC_memcpy
void *memcpy(void *d, const void *s, unsigned long n)
{
    unsigned char *dd = d;
    const unsigned char *ss = s;
    unsigned long i;
    for (i = 0; i < n; i++)
        dd[i] = ss[i];
    return d;
}
#endif

#ifdef FILC_LIBC_memmove
void *memmove(void *d, const void *s, unsigned long n)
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
#endif

#ifdef FILC_LIBC_memset
void *memset(void *d, int c, unsigned long n)
{
    unsigned char *dd = d;
    unsigned long i;
    for (i = 0; i < n; i++)
        dd[i] = (unsigned char)c;
    return d;
}
#endif

#ifdef FILC_LIBC_memcmp
int memcmp(const void *a, const void *b, unsigned long n)
{
    const unsigned char *aa = a, *bb = b;
    unsigned long i;
    for (i = 0; i < n; i++) {
        if (aa[i] != bb[i])
            return (int)aa[i] - (int)bb[i];
    }
    return 0;
}
#endif

#ifdef FILC_LIBC_write
extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);
extern int *__errno_location(void);

long write(int fd, const void *buf, unsigned long n)
{
    const unsigned char *b = buf;
    unsigned long i;
    unsigned char sink;
    long r;
    sink = 0;
    for (i = 0; i < n; i++)
        sink |= b[i];
    (void)sink;
    r = filc_syscall(1, fd, (long)buf, (long)n, 0, 0, 0);
    if (r < 0)
        *__errno_location() = (int)-r;
    return r;
}
#endif

#ifdef FILC_LIBC_exit
extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);

extern void filc_run_fini(void);

void exit(int code)
{
    filc_run_fini();
    filc_syscall(231, code, 0, 0, 0, 0, 0);
    for (;;)
        ;
}
#endif

#ifdef FILC_LIBC_malloc
extern void *filc_malloc(unsigned long n);

void *malloc(unsigned long n)
{
    return filc_malloc(n);
}
#endif

#ifdef FILC_LIBC_free
extern void filc_free(void *lower, void *ptr);

void free(void *p)
{
    if (p)
        filc_free(p, p);
}
#endif

#ifdef FILC_LIBC_calloc
extern void *filc_calloc(unsigned long n, unsigned long s);

void *calloc(unsigned long n, unsigned long s)
{
    return filc_calloc(n, s);
}
#endif

#ifdef FILC_LIBC_realloc
extern void *filc_realloc(void *lower, void *ptr, unsigned long n);

void *realloc(void *p, unsigned long n)
{
    return filc_realloc(p, p, n);
}
#endif

#ifdef FILC_LIBC_open
extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);
extern int *__errno_location(void);

int open(const char *path, int flags, unsigned mode)
{
    const char *s = path;
    int r;
    while (*s)
        s++;
    r = (int)filc_syscall(2, (long)path, flags, (long)mode, 0, 0, 0);
    if (r < 0)
        *__errno_location() = -r;
    return r;
}
#endif

#ifdef FILC_LIBC_read
extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);
extern int *__errno_location(void);

long read(int fd, void *buf, unsigned long n)
{
    unsigned char *b = buf;
    unsigned long i;
    unsigned char sink;
    long r;
    for (i = 0; i < n; i++) {
        sink = b[i];
        b[i] = sink;
    }
    r = filc_syscall(0, fd, (long)buf, (long)n, 0, 0, 0);
    if (r < 0)
        *__errno_location() = (int)-r;
    return r;
}
#endif

#ifdef FILC_LIBC_close
extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);
extern int *__errno_location(void);

int close(int fd)
{
    int r = (int)filc_syscall(3, fd, 0, 0, 0, 0, 0);
    if (r < 0)
        *__errno_location() = -r;
    return r;
}
#endif

#ifdef FILC_LIBC_lseek
extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);
extern int *__errno_location(void);

long lseek(int fd, long offset, int whence)
{
    long r = filc_syscall(8, fd, offset, whence, 0, 0, 0);
    if (r < 0)
        *__errno_location() = (int)-r;
    return r;
}
#endif

#ifdef FILC_LIBC_strcmp
int strcmp(const char *a, const char *b)
{
    for (;;) {
        unsigned char ca = (unsigned char)*a;
        unsigned char cb = (unsigned char)*b;
        if (ca != cb || ca == 0)
            return (int)ca - (int)cb;
        a++;
        b++;
    }
}
#endif

#ifdef FILC_LIBC_strncmp
int strncmp(const char *a, const char *b, unsigned long n)
{
    unsigned long i;
    for (i = 0; i < n; i++) {
        unsigned char ca = (unsigned char)a[i];
        unsigned char cb = (unsigned char)b[i];
        if (ca != cb || ca == 0)
            return (int)ca - (int)cb;
    }
    return 0;
}
#endif

#ifdef FILC_LIBC_strcpy
char *strcpy(char *d, const char *s)
{
    char *p = d;
    for (;;) {
        char c = *s;
        *p = c;
        if (c == 0)
            return d;
        s++;
        p++;
    }
}
#endif

#ifdef FILC_LIBC_strncpy
char *strncpy(char *d, const char *s, unsigned long n)
{
    unsigned long i;
    for (i = 0; i < n; i++) {
        char c = s[i];
        d[i] = c;
        if (c == 0) {
            for (i++; i < n; i++)
                d[i] = 0;
            return d;
        }
    }
    return d;
}
#endif

#ifdef FILC_LIBC_strchr
char *strchr(const char *s, int c)
{
    char ch = (char)c;
    for (;;) {
        if (*s == ch)
            return (char *)s;
        if (*s == 0)
            return 0;
        s++;
    }
}
#endif

#ifdef FILC_LIBC_strrchr
char *strrchr(const char *s, int c)
{
    const char *hit = 0;
    char ch = (char)c;
    for (;;) {
        if (*s == ch)
            hit = s;
        if (*s == 0)
            return (char *)hit;
        s++;
    }
}
#endif

#ifdef FILC_LIBC_strcat
char *strcat(char *d, const char *s)
{
    char *p = d;
    while (*p)
        p++;
    for (;;) {
        char c = *s;
        *p = c;
        if (c == 0)
            return d;
        s++;
        p++;
    }
}
#endif

#ifdef FILC_LIBC_strncat
char *strncat(char *d, const char *s, unsigned long n)
{
    char *p = d;
    unsigned long i;
    while (*p)
        p++;
    for (i = 0; i < n; i++) {
        char c = s[i];
        if (c == 0)
            break;
        p[i] = c;
    }
    p[i] = 0;
    return d;
}
#endif

#ifdef FILC_LIBC_strdup
extern void *filc_malloc(unsigned long n);

char *strdup(const char *s)
{
    unsigned long n = 0;
    unsigned long i;
    char *d;
    while (s[n])
        n++;
    d = filc_malloc(n + 1);
    if (!d)
        return 0;
    for (i = 0; i <= n; i++)
        d[i] = s[i];
    return d;
}
#endif

#ifdef FILC_LIBC_memchr
void *memchr(const void *s, int c, unsigned long n)
{
    const unsigned char *p = s;
    unsigned char uc = (unsigned char)c;
    unsigned long i;
    for (i = 0; i < n; i++) {
        if (p[i] == uc)
            return (void *)(p + i);
    }
    return 0;
}
#endif

#ifdef FILC_LIBC_strstr
char *strstr(const char *h, const char *n)
{
    if (*n == 0)
        return (char *)h;
    for (;;) {
        unsigned long i;
        if (*h == 0)
            return 0;
        i = 0;
        for (;;) {
            char nc = n[i];
            if (nc == 0)
                return (char *)h;
            if (h[i] != nc)
                break;
            i++;
        }
        h++;
    }
}
#endif

#ifdef FILC_LIBC_strspn
unsigned long strspn(const char *s, const char *accept)
{
    unsigned long n = 0;
    while (s[n]) {
        const char *a = accept;
        while (*a && (unsigned char)*a != (unsigned char)s[n])
            a++;
        if (*a == 0)
            return n;
        n++;
    }
    return n;
}
#endif

#ifdef FILC_LIBC_strcspn
unsigned long strcspn(const char *s, const char *reject)
{
    unsigned long n = 0;
    while (s[n]) {
        const char *a = reject;
        while (*a && (unsigned char)*a != (unsigned char)s[n])
            a++;
        if (*a != 0)
            return n;
        n++;
    }
    return n;
}
#endif

#ifdef FILC_LIBC_strpbrk
char *strpbrk(const char *s, const char *accept)
{
    while (*s) {
        const char *a = accept;
        while (*a && (unsigned char)*a != (unsigned char)*s)
            a++;
        if (*a != 0)
            return (char *)s;
        s++;
    }
    return 0;
}
#endif

#ifdef FILC_LIBC_strtok
char *strtok(char *s, const char *delim)
{
    static char *save;
    char *tok;
    unsigned char ch;
    const char *d;

    if (!s)
        s = save;
    if (!s)
        return 0;
    for (;;) {
        ch = (unsigned char)*s;
        if (ch == 0) {
            save = s;
            return 0;
        }
        d = delim;
        while (*d && (unsigned char)*d != ch)
            d++;
        if (*d == 0)
            break;
        s++;
    }
    tok = s;
    for (;;) {
        ch = (unsigned char)*s;
        if (ch == 0) {
            save = s;
            return tok;
        }
        d = delim;
        while (*d && (unsigned char)*d != ch)
            d++;
        if (*d != 0) {
            *s = 0;
            save = s + 1;
            return tok;
        }
        s++;
    }
}
#endif

#ifdef FILC_LIBC_strtok_r
char *strtok_r(char *s, const char *delim, char **saveptr)
{
    char *tok;
    unsigned char ch;
    const char *d;

    if (!s)
        s = *saveptr;
    if (!s)
        return 0;
    for (;;) {
        ch = (unsigned char)*s;
        if (ch == 0) {
            *saveptr = s;
            return 0;
        }
        d = delim;
        while (*d && (unsigned char)*d != ch)
            d++;
        if (*d == 0)
            break;
        s++;
    }
    tok = s;
    for (;;) {
        ch = (unsigned char)*s;
        if (ch == 0) {
            *saveptr = s;
            return tok;
        }
        d = delim;
        while (*d && (unsigned char)*d != ch)
            d++;
        if (*d != 0) {
            *s = 0;
            *saveptr = s + 1;
            return tok;
        }
        s++;
    }
}
#endif

#ifdef FILC_LIBC_strerror
static const char *const filc_err_text[] = {
    "Success",
    "Operation not permitted",
    "No such file or directory",
    "No such process",
    "Interrupted system call",
    "Input/output error",
    "No such device or address",
    "Argument list too long",
    "Exec format error",
    "Bad file descriptor",
    "No child processes",
    "Resource temporarily unavailable",
    "Cannot allocate memory",
    "Permission denied",
    "Bad address",
    "Block device required",
    "Device or resource busy",
    "File exists",
    "Invalid cross-device link",
    "No such device",
    "Not a directory",
    "Is a directory",
    "Invalid argument",
    "Too many open files in system",
    "Too many open files",
    "Inappropriate ioctl for device",
    "Text file busy",
    "File too large",
    "No space left on device",
    "Illegal seek",
    "Read-only file system",
    "Too many links",
    "Broken pipe",
    "Numerical argument out of domain",
    "Numerical result out of range",
    "Resource deadlock avoided",
    "File name too long",
    "No locks available",
    "Function not implemented",
    "Directory not empty",
    "Too many levels of symbolic links",
    0,
    "No message of desired type",
    "Identifier removed",
    "Channel number out of range",
    "Level 2 not synchronized",
    "Level 3 halted",
    "Level 3 reset",
    "Link number out of range",
    "Protocol driver not attached",
    "No CSI structure available",
    "Level 2 halted",
    "Invalid exchange",
    "Invalid request descriptor",
    "Exchange full",
    "No anode",
    "Invalid request code",
    "Invalid slot",
    0,
    "Bad font file format",
    "Device not a stream",
    "No data available",
    "Timer expired",
    "Out of streams resources",
    "Machine is not on the network",
    "Package not installed",
    "Object is remote",
    "Link has been severed",
    "Advertise error",
    "Srmount error",
    "Communication error on send",
    "Protocol error",
    "Multihop attempted",
    "RFS specific error",
    "Bad message",
    "Value too large for defined data type",
    "Name not unique on network",
    "File descriptor in bad state",
    "Remote address changed",
    "Can not access a needed shared library",
    "Accessing a corrupted shared library",
    ".lib section in a.out corrupted",
    "Attempting to link in too many shared libraries",
    "Cannot exec a shared library directly",
    "Invalid or incomplete multibyte or wide character",
    "Interrupted system call should be restarted",
    "Streams pipe error",
    "Too many users",
    "Socket operation on non-socket",
    "Destination address required",
    "Message too long",
    "Protocol wrong type for socket",
    "Protocol not available",
    "Protocol not supported",
    "Socket type not supported",
    "Operation not supported",
    "Protocol family not supported",
    "Address family not supported by protocol",
    "Address already in use",
    "Cannot assign requested address",
    "Network is down",
    "Network is unreachable",
    "Network dropped connection on reset",
    "Software caused connection abort",
    "Connection reset by peer",
    "No buffer space available",
    "Transport endpoint is already connected",
    "Transport endpoint is not connected",
    "Cannot send after transport endpoint shutdown",
    "Too many references: cannot splice",
    "Connection timed out",
    "Connection refused",
    "Host is down",
    "No route to host",
    "Operation already in progress",
    "Operation now in progress",
    "Stale file handle",
    "Structure needs cleaning",
    "Not a XENIX named type file",
    "No XENIX semaphores available",
    "Is a named type file",
    "Remote I/O error",
    "Disk quota exceeded",
    "No medium found",
    "Wrong medium type",
    "Operation canceled",
    "Required key not available",
    "Key has expired",
    "Key has been revoked",
    "Key was rejected by service",
    "Owner died",
    "State not recoverable",
    "Operation not possible due to RF-kill",
    "Memory page has hardware error",
};

/* Later calls replace this text. Known messages are separate literals. */
static char filc_err_unk[32];

static char *filc_err_unknown(int err)
{
    char digs[16];
    int n = 0;
    unsigned u;
    char *p = filc_err_unk;
    const char *pre = "Unknown error ";
    int neg = err < 0;
    if (neg)
        u = 0u - (unsigned)err;
    else
        u = (unsigned)err;
    if (u == 0)
        digs[n++] = '0';
    while (u) {
        digs[n++] = (char)('0' + (u % 10));
        u /= 10;
    }
    while (*pre)
        *p++ = *pre++;
    if (neg)
        *p++ = '-';
    while (n > 0)
        *p++ = digs[--n];
    *p = 0;
    return filc_err_unk;
}

char *strerror(int err)
{
    if ((unsigned)err < sizeof filc_err_text / sizeof filc_err_text[0]) {
        const char *s = filc_err_text[err];
        if (s)
            return (char *)s;
    }
    return filc_err_unknown(err);
}
#endif

#ifdef FILC_LIBC_strcoll
/* This libc has no locale. Collation is unsigned byte order. */
int strcoll(const char *a, const char *b)
{
    for (;;) {
        unsigned char ca = (unsigned char)*a;
        unsigned char cb = (unsigned char)*b;
        if (ca != cb || ca == 0)
            return (int)ca - (int)cb;
        a++;
        b++;
    }
}
#endif

#ifdef FILC_LIBC_strxfrm
/* This libc has no locale. The transform is a copy. n == 0 does not
 * touch dest. A count above the length writes the NUL and stops. A
 * shorter count copies that many bytes and no NUL. */
unsigned long strxfrm(char *dest, const char *src, unsigned long n)
{
    unsigned long len = 0;
    unsigned long i;
    unsigned long copy;

    while (src[len])
        len++;
    if (n == 0)
        return len;
    copy = n > len ? len + 1 : n;
    for (i = 0; i < copy; i++)
        dest[i] = src[i];
    return len;
}
#endif

#ifdef FILC_LIBC_setlocale
/* Categories 0..12 are LC_* from this host's locale.h. The locale
 * stays C. "POSIX" is that same locale under the other name. One
 * name is shared by every category and every thread. */
static const char filc_loc_c[] = "C";
static const char filc_loc_posix[] = "POSIX";
static int filc_loc_is_posix;

extern int *__errno_location(void);

static int filc_loc_eq(const char *s, const char *name)
{
    for (;;) {
        unsigned char a = (unsigned char)*s;
        unsigned char b = (unsigned char)*name;
        if (a != b || a == 0)
            return a == b;
        s++;
        name++;
    }
}

char *setlocale(int category, const char *locale)
{
    if (category < 0 || category > 12) {
        *__errno_location() = 22;
        return 0;
    }
    if (!locale) {
        if (filc_loc_is_posix)
            return (char *)filc_loc_posix;
        return (char *)filc_loc_c;
    }
    if (filc_loc_eq(locale, filc_loc_c)) {
        filc_loc_is_posix = 0;
        return (char *)filc_loc_c;
    }
    if (filc_loc_eq(locale, filc_loc_posix)) {
        filc_loc_is_posix = 1;
        return (char *)filc_loc_posix;
    }
    *__errno_location() = 22;
    return 0;
}
#endif

#ifdef FILC_LIBC_localeconv
#include <locale.h>

/* C locale. 127 is CHAR_MAX on this host. Empty fields share one
 * string. The struct is const, so a store panics. */
static const char filc_lconv_dot[] = ".";
static const char filc_lconv_empty[] = "";

static const struct lconv filc_lconv = {
    .decimal_point = (char *)filc_lconv_dot,
    .thousands_sep = (char *)filc_lconv_empty,
    .grouping = (char *)filc_lconv_empty,
    .int_curr_symbol = (char *)filc_lconv_empty,
    .currency_symbol = (char *)filc_lconv_empty,
    .mon_decimal_point = (char *)filc_lconv_empty,
    .mon_thousands_sep = (char *)filc_lconv_empty,
    .mon_grouping = (char *)filc_lconv_empty,
    .positive_sign = (char *)filc_lconv_empty,
    .negative_sign = (char *)filc_lconv_empty,
    .int_frac_digits = 127,
    .frac_digits = 127,
    .p_cs_precedes = 127,
    .p_sep_by_space = 127,
    .n_cs_precedes = 127,
    .n_sep_by_space = 127,
    .p_sign_posn = 127,
    .n_sign_posn = 127,
    .int_p_cs_precedes = 127,
    .int_p_sep_by_space = 127,
    .int_n_cs_precedes = 127,
    .int_n_sep_by_space = 127,
    .int_p_sign_posn = 127,
    .int_n_sign_posn = 127,
};

struct lconv *localeconv(void)
{
    return (struct lconv *)&filc_lconv;
}
#endif

#ifdef FILC_LIBC_strtol
/* Bases 0 and 2..36. A 0x prefix counts only when a hex digit
 * follows. No conversion leaves errno alone. An unsupported base
 * sets errno to 22 and does not write endptr. Overflow sets errno
 * to 34 and still consumes every digit. */
extern int *__errno_location(void);

static int filc_strtol_space(unsigned char c)
{
    return c == ' ' || c == '\t' || c == '\n'
        || c == '\v' || c == '\f' || c == '\r';
}

static int filc_strtol_digit(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'z')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'Z')
        return c - 'A' + 10;
    return -1;
}

long strtol(const char *s, char **end, int base)
{
    const char *start = s;
    const char *p;
    unsigned long acc = 0;
    unsigned long lim;
    unsigned long ub;
    int neg = 0;
    int any = 0;
    int overflow = 0;
    int d;

    if (base < 0 || base == 1 || base > 36) {
        *__errno_location() = 22;
        return 0;
    }
    p = s;
    while (filc_strtol_space((unsigned char)*p))
        p++;
    if (*p == '+' || *p == '-') {
        neg = *p == '-';
        p++;
    }
    if ((base == 0 || base == 16) && *p == '0'
        && (p[1] == 'x' || p[1] == 'X')) {
        d = filc_strtol_digit((unsigned char)p[2]);
        if (d >= 0 && d < 16) {
            p += 2;
            if (base == 0)
                base = 16;
        }
    }
    if (base == 0)
        base = *p == '0' ? 8 : 10;
    ub = (unsigned long)base;
    lim = neg ? 9223372036854775807UL + 1UL : 9223372036854775807UL;
    for (;;) {
        d = filc_strtol_digit((unsigned char)*p);
        if (d < 0 || d >= base)
            break;
        any = 1;
        if (!overflow) {
            if (acc > lim / ub
                || (acc == lim / ub && (unsigned long)d > lim % ub))
                overflow = 1;
            else
                acc = acc * ub + (unsigned long)d;
        }
        p++;
    }
    if (end)
        *end = (char *)(any ? p : start);
    if (!any)
        return 0;
    if (overflow) {
        *__errno_location() = 34;
        if (neg)
            return -9223372036854775807L - 1;
        return 9223372036854775807L;
    }
    if (neg) {
        if (acc > 9223372036854775807UL)
            return -9223372036854775807L - 1;
        return -(long)acc;
    }
    return (long)acc;
}
#endif

#ifdef FILC_LIBC_strtoul
/* Same subject as strtol. A minus sign wraps in unsigned arithmetic.
 * Overflow is ULONG_MAX for either sign. */
extern int *__errno_location(void);

static int filc_strtoul_space(unsigned char c)
{
    return c == ' ' || c == '\t' || c == '\n'
        || c == '\v' || c == '\f' || c == '\r';
}

static int filc_strtoul_digit(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'z')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'Z')
        return c - 'A' + 10;
    return -1;
}

unsigned long strtoul(const char *s, char **end, int base)
{
    const char *start = s;
    const char *p;
    unsigned long acc = 0;
    unsigned long lim;
    unsigned long ub;
    int neg = 0;
    int any = 0;
    int overflow = 0;
    int d;

    if (base < 0 || base == 1 || base > 36) {
        *__errno_location() = 22;
        return 0;
    }
    p = s;
    while (filc_strtoul_space((unsigned char)*p))
        p++;
    if (*p == '+' || *p == '-') {
        neg = *p == '-';
        p++;
    }
    if ((base == 0 || base == 16) && *p == '0'
        && (p[1] == 'x' || p[1] == 'X')) {
        d = filc_strtoul_digit((unsigned char)p[2]);
        if (d >= 0 && d < 16) {
            p += 2;
            if (base == 0)
                base = 16;
        }
    }
    if (base == 0)
        base = *p == '0' ? 8 : 10;
    ub = (unsigned long)base;
    lim = ~0UL;
    for (;;) {
        d = filc_strtoul_digit((unsigned char)*p);
        if (d < 0 || d >= base)
            break;
        any = 1;
        if (!overflow) {
            if (acc > lim / ub
                || (acc == lim / ub && (unsigned long)d > lim % ub))
                overflow = 1;
            else
                acc = acc * ub + (unsigned long)d;
        }
        p++;
    }
    if (end)
        *end = (char *)(any ? p : start);
    if (!any)
        return 0;
    if (overflow) {
        *__errno_location() = 34;
        return ~0UL;
    }
    if (neg)
        return 0UL - acc;
    return acc;
}
#endif

#ifdef FILC_LIBC_strtoll
/* Same subject as strtol. The range is long long. */
extern int *__errno_location(void);

static int filc_strtoll_space(unsigned char c)
{
    return c == ' ' || c == '\t' || c == '\n'
        || c == '\v' || c == '\f' || c == '\r';
}

static int filc_strtoll_digit(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'z')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'Z')
        return c - 'A' + 10;
    return -1;
}

long long strtoll(const char *s, char **end, int base)
{
    const char *start = s;
    const char *p;
    unsigned long long acc = 0;
    unsigned long long lim;
    unsigned long long ub;
    int neg = 0;
    int any = 0;
    int overflow = 0;
    int d;

    if (base < 0 || base == 1 || base > 36) {
        *__errno_location() = 22;
        return 0;
    }
    p = s;
    while (filc_strtoll_space((unsigned char)*p))
        p++;
    if (*p == '+' || *p == '-') {
        neg = *p == '-';
        p++;
    }
    if ((base == 0 || base == 16) && *p == '0'
        && (p[1] == 'x' || p[1] == 'X')) {
        d = filc_strtoll_digit((unsigned char)p[2]);
        if (d >= 0 && d < 16) {
            p += 2;
            if (base == 0)
                base = 16;
        }
    }
    if (base == 0)
        base = *p == '0' ? 8 : 10;
    ub = (unsigned long long)base;
    lim = neg ? 9223372036854775807ULL + 1ULL
              : 9223372036854775807ULL;
    for (;;) {
        d = filc_strtoll_digit((unsigned char)*p);
        if (d < 0 || d >= base)
            break;
        any = 1;
        if (!overflow) {
            if (acc > lim / ub
                || (acc == lim / ub && (unsigned long long)d > lim % ub))
                overflow = 1;
            else
                acc = acc * ub + (unsigned long long)d;
        }
        p++;
    }
    if (end)
        *end = (char *)(any ? p : start);
    if (!any)
        return 0;
    if (overflow) {
        *__errno_location() = 34;
        if (neg)
            return -9223372036854775807LL - 1;
        return 9223372036854775807LL;
    }
    if (neg) {
        if (acc > 9223372036854775807ULL)
            return -9223372036854775807LL - 1;
        return -(long long)acc;
    }
    return (long long)acc;
}
#endif

#ifdef FILC_LIBC_strtoull
/* Same subject as strtoul. The range is unsigned long long. */
extern int *__errno_location(void);

static int filc_strtoull_space(unsigned char c)
{
    return c == ' ' || c == '\t' || c == '\n'
        || c == '\v' || c == '\f' || c == '\r';
}

static int filc_strtoull_digit(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'z')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'Z')
        return c - 'A' + 10;
    return -1;
}

unsigned long long strtoull(const char *s, char **end, int base)
{
    const char *start = s;
    const char *p;
    unsigned long long acc = 0;
    unsigned long long lim;
    unsigned long long ub;
    int neg = 0;
    int any = 0;
    int overflow = 0;
    int d;

    if (base < 0 || base == 1 || base > 36) {
        *__errno_location() = 22;
        return 0;
    }
    p = s;
    while (filc_strtoull_space((unsigned char)*p))
        p++;
    if (*p == '+' || *p == '-') {
        neg = *p == '-';
        p++;
    }
    if ((base == 0 || base == 16) && *p == '0'
        && (p[1] == 'x' || p[1] == 'X')) {
        d = filc_strtoull_digit((unsigned char)p[2]);
        if (d >= 0 && d < 16) {
            p += 2;
            if (base == 0)
                base = 16;
        }
    }
    if (base == 0)
        base = *p == '0' ? 8 : 10;
    ub = (unsigned long long)base;
    lim = ~0ULL;
    for (;;) {
        d = filc_strtoull_digit((unsigned char)*p);
        if (d < 0 || d >= base)
            break;
        any = 1;
        if (!overflow) {
            if (acc > lim / ub
                || (acc == lim / ub && (unsigned long long)d > lim % ub))
                overflow = 1;
            else
                acc = acc * ub + (unsigned long long)d;
        }
        p++;
    }
    if (end)
        *end = (char *)(any ? p : start);
    if (!any)
        return 0;
    if (overflow) {
        *__errno_location() = 34;
        return ~0ULL;
    }
    if (neg)
        return 0ULL - acc;
    return acc;
}
#endif

#ifdef FILC_LIBC_atoi
/* Base 10. The result is the low 32 bits of a long conversion.
 * Overflow of that long sets errno to 34. */
extern int *__errno_location(void);

static int filc_atoi_space(unsigned char c)
{
    return c == ' ' || c == '\t' || c == '\n'
        || c == '\v' || c == '\f' || c == '\r';
}

static int filc_atoi_digit(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    return -1;
}

int atoi(const char *s)
{
    const char *p;
    unsigned long acc = 0;
    unsigned long lim;
    int neg = 0;
    int any = 0;
    int overflow = 0;
    int d;
    unsigned long bits;

    p = s;
    while (filc_atoi_space((unsigned char)*p))
        p++;
    if (*p == '+' || *p == '-') {
        neg = *p == '-';
        p++;
    }
    lim = neg ? 9223372036854775807UL + 1UL : 9223372036854775807UL;
    for (;;) {
        d = filc_atoi_digit((unsigned char)*p);
        if (d < 0)
            break;
        any = 1;
        if (!overflow) {
            if (acc > lim / 10UL
                || (acc == lim / 10UL && (unsigned long)d > lim % 10UL))
                overflow = 1;
            else
                acc = acc * 10UL + (unsigned long)d;
        }
        p++;
    }
    if (!any)
        return 0;
    if (overflow) {
        *__errno_location() = 34;
        bits = neg ? 9223372036854775807UL + 1UL
                   : 9223372036854775807UL;
        return (int)(unsigned int)bits;
    }
    if (neg)
        bits = 0UL - acc;
    else
        bits = acc;
    return (int)(unsigned int)bits;
}
#endif

#ifdef FILC_LIBC_atol
/* Base 10. The result is the long conversion. Overflow sets errno
 * to 34. */
extern int *__errno_location(void);

static int filc_atol_space(unsigned char c)
{
    return c == ' ' || c == '\t' || c == '\n'
        || c == '\v' || c == '\f' || c == '\r';
}

static int filc_atol_digit(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    return -1;
}

long atol(const char *s)
{
    const char *p;
    unsigned long acc = 0;
    unsigned long lim;
    int neg = 0;
    int any = 0;
    int overflow = 0;
    int d;

    p = s;
    while (filc_atol_space((unsigned char)*p))
        p++;
    if (*p == '+' || *p == '-') {
        neg = *p == '-';
        p++;
    }
    lim = neg ? 9223372036854775807UL + 1UL : 9223372036854775807UL;
    for (;;) {
        d = filc_atol_digit((unsigned char)*p);
        if (d < 0)
            break;
        any = 1;
        if (!overflow) {
            if (acc > lim / 10UL
                || (acc == lim / 10UL && (unsigned long)d > lim % 10UL))
                overflow = 1;
            else
                acc = acc * 10UL + (unsigned long)d;
        }
        p++;
    }
    if (!any)
        return 0;
    if (overflow) {
        *__errno_location() = 34;
        if (neg)
            return -9223372036854775807L - 1;
        return 9223372036854775807L;
    }
    if (neg) {
        if (acc > 9223372036854775807UL)
            return -9223372036854775807L - 1;
        return -(long)acc;
    }
    return (long)acc;
}
#endif

#ifdef FILC_LIBC_atoll
/* Base 10. The result is the long long conversion. Overflow sets
 * errno to 34. */
extern int *__errno_location(void);

static int filc_atoll_space(unsigned char c)
{
    return c == ' ' || c == '\t' || c == '\n'
        || c == '\v' || c == '\f' || c == '\r';
}

static int filc_atoll_digit(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    return -1;
}

long long atoll(const char *s)
{
    const char *p;
    unsigned long long acc = 0;
    unsigned long long lim;
    int neg = 0;
    int any = 0;
    int overflow = 0;
    int d;

    p = s;
    while (filc_atoll_space((unsigned char)*p))
        p++;
    if (*p == '+' || *p == '-') {
        neg = *p == '-';
        p++;
    }
    lim = neg ? 9223372036854775807ULL + 1ULL
              : 9223372036854775807ULL;
    for (;;) {
        d = filc_atoll_digit((unsigned char)*p);
        if (d < 0)
            break;
        any = 1;
        if (!overflow) {
            if (acc > lim / 10ULL
                || (acc == lim / 10ULL && (unsigned long long)d > lim % 10ULL))
                overflow = 1;
            else
                acc = acc * 10ULL + (unsigned long long)d;
        }
        p++;
    }
    if (!any)
        return 0;
    if (overflow) {
        *__errno_location() = 34;
        if (neg)
            return -9223372036854775807LL - 1;
        return 9223372036854775807LL;
    }
    if (neg) {
        if (acc > 9223372036854775807ULL)
            return -9223372036854775807LL - 1;
        return -(long long)acc;
    }
    return (long long)acc;
}
#endif

#ifdef FILC_LIBC_atof
/* Decimal and hex subject, plus inf and nan. No end pointer.
 * Overflow and inexact underflow set errno to 34. */
extern int *__errno_location(void);

static int filc_atof_sp(unsigned char c)
{
    return c == ' ' || c == '\t' || c == '\n'
        || c == '\v' || c == '\f' || c == '\r';
}

static int filc_atof_dec(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    return -1;
}

static int filc_atof_hex(unsigned char c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

static int filc_atof_fold(unsigned char c)
{
    if (c >= 'A' && c <= 'Z')
        return c - 'A' + 'a';
    return c;
}

static int filc_atof_word(const char *p, char a, char b, char c)
{
    return filc_atof_fold((unsigned char)p[0]) == a
        && filc_atof_fold((unsigned char)p[1]) == b
        && filc_atof_fold((unsigned char)p[2]) == c;
}

static double filc_atof_dbl(unsigned long long b)
{
    union { unsigned long long u; double d; } u;
    u.u = b;
    return u.d;
}

static unsigned long long filc_atof_bits(double d)
{
    union { unsigned long long u; double d; } u;
    u.d = d;
    return u.u;
}

static long double filc_atof_u2ld(unsigned long long u)
{
    unsigned hi = (unsigned)(u >> 32);
    unsigned lo = (unsigned)u;
    long double h = (long double)(double)hi;
    long double l = (long double)(double)lo;
    return h * 4294967296.0L + l;
}

static long double filc_atof_p10(int e)
{
    long double r = 1.0L;
    long double b = 10.0L;
    if (e < 0)
        e = -e;
    while (e) {
        if (e & 1)
            r *= b;
        e >>= 1;
        if (e)
            b *= b;
    }
    return r;
}

static long double filc_atof_p2(int e)
{
    long double r = 1.0L;
    long double b = 2.0L;
    int neg = e < 0;
    if (neg)
        e = -e;
    while (e) {
        if (e & 1)
            r *= b;
        e >>= 1;
        if (e)
            b *= b;
    }
    return neg ? 1.0L / r : r;
}

static void filc_atof_addexp(int *exp10, int ev, int neg)
{
    if (ev > 1000000)
        ev = 1000000;
    if (!neg) {
        if (*exp10 > 1000000 - ev)
            *exp10 = 1000000;
        else
            *exp10 += ev;
    } else {
        if (*exp10 < -1000000 + ev)
            *exp10 = -1000000;
        else
            *exp10 -= ev;
    }
}

static double filc_atof_finish(long double x, int nz)
{
    double d;
    unsigned long long b;
    int exp;

    d = (double)x;
    if (!nz)
        return d;
    b = filc_atof_bits(d);
    exp = (int)((b >> 52) & 0x7ff);
    if (exp == 0x7ff) {
        *__errno_location() = 34;
        return d;
    }
    if (d == 0.0) {
        *__errno_location() = 34;
        return d;
    }
    if (exp == 0 && (long double)d != x && (long double)d != -x) {
        *__errno_location() = 34;
        return d;
    }
    return d;
}

static unsigned long long filc_atof_pay(const char *s, const char *end)
{
    unsigned long long acc = 0;
    int base = 10;
    int any = 0;
    int d;

    if (s == end)
        return 0;
    if (*s == '0' && s + 1 != end && (s[1] == 'x' || s[1] == 'X')) {
        base = 16;
        s += 2;
    } else if (*s == '0') {
        base = 8;
    }
    for (; s != end; s++) {
        d = base == 16 ? filc_atof_hex((unsigned char)*s)
                       : filc_atof_dec((unsigned char)*s);
        if (d < 0 || d >= base)
            return 0;
        any = 1;
        acc = acc * (unsigned)base + (unsigned)d;
    }
    if (!any)
        return 0;
    return acc;
}

double atof(const char *s)
{
    const char *p;
    int neg = 0;
    int saw = 0;
    int nz = 0;
    int dot = 0;
    int nd = 0;
    int exp10 = 0;
    int extra = -1;
    int sticky = 0;
    int d;
    unsigned long long sig;
    long double x;

    p = s;
    while (filc_atof_sp((unsigned char)*p))
        p++;
    if (*p == '+' || *p == '-') {
        neg = *p == '-';
        p++;
    }
    if (filc_atof_word(p, 'i', 'n', 'f'))
        return filc_atof_dbl(neg ? 0xfff0000000000000ULL
                                 : 0x7ff0000000000000ULL);
    if (filc_atof_word(p, 'n', 'a', 'n')) {
        unsigned long long pay = 0;
        unsigned long long b;
        p += 3;
        if (*p == '(') {
            const char *q = p + 1;
            const char *r = q;
            while (*r && *r != ')')
                r++;
            if (*r == ')')
                pay = filc_atof_pay(q, r);
        }
        b = 0x7ff8000000000000ULL | (pay & 0x7ffffffffffffULL);
        if (neg)
            b |= 0x8000000000000000ULL;
        return filc_atof_dbl(b);
    }
    if (*p == '0' && (p[1] == 'x' || p[1] == 'X')) {
        const char *q = p + 2;
        const char *t = *q == '.' ? q + 1 : q;
        if (filc_atof_hex((unsigned char)*t) >= 0) {
            int bexp = 0;
            int nh = 0;
            int hx = -1;
            int hs = 0;
            unsigned long long h = 0;
            p = q;
            for (;;) {
                if (!dot && *p == '.') {
                    dot = 1;
                    p++;
                    continue;
                }
                d = filc_atof_hex((unsigned char)*p);
                if (d < 0)
                    break;
                p++;
                saw = 1;
                if (d)
                    nz = 1;
                if (d == 0 && nh == 0) {
                    if (dot)
                        bexp -= 4;
                    continue;
                }
                if (nh < 16) {
                    h = (h << 4) + (unsigned)d;
                    nh++;
                    if (dot)
                        bexp -= 4;
                } else {
                    if (hx < 0)
                        hx = d;
                    else if (d)
                        hs = 1;
                    if (!dot)
                        bexp += 4;
                }
            }
            if (*p == 'p' || *p == 'P') {
                const char *e = p + 1;
                int es = 0;
                if (*e == '+' || *e == '-') {
                    es = *e == '-';
                    e++;
                }
                if (filc_atof_dec((unsigned char)*e) >= 0) {
                    int ev = 0;
                    p = e;
                    while ((d = filc_atof_dec((unsigned char)*p)) >= 0) {
                        if (ev < 1000000)
                            ev = ev * 10 + d;
                        p++;
                    }
                    if (es)
                        bexp -= ev;
                    else
                        bexp += ev;
                }
            }
            if (hx >= 0) {
                if (hx > 8 || (hx == 8 && (hs || (h & 1)))) {
                    h++;
                    if (h == 0) {
                        h = 1;
                        bexp += 64;
                    }
                }
            }
            if (!nz)
                return neg ? -0.0 : 0.0;
            x = filc_atof_u2ld(h) * filc_atof_p2(bexp);
            return filc_atof_finish(neg ? -x : x, 1);
        }
    }
    sig = 0;
    for (;;) {
        if (!dot && *p == '.') {
            dot = 1;
            p++;
            continue;
        }
        d = filc_atof_dec((unsigned char)*p);
        if (d < 0)
            break;
        p++;
        saw = 1;
        if (d)
            nz = 1;
        if (d == 0 && nd == 0) {
            if (dot)
                exp10--;
            continue;
        }
        if (nd < 18) {
            sig = sig * 10 + (unsigned)d;
            nd++;
            if (dot)
                exp10--;
        } else {
            if (extra < 0)
                extra = d;
            else if (d)
                sticky = 1;
            if (!dot)
                exp10++;
        }
    }
    if (!saw)
        return 0.0;
    if (*p == 'e' || *p == 'E') {
        const char *e = p + 1;
        int es = 0;
        if (*e == '+' || *e == '-') {
            es = *e == '-';
            e++;
        }
        if (filc_atof_dec((unsigned char)*e) >= 0) {
            int ev = 0;
            p = e;
            while ((d = filc_atof_dec((unsigned char)*p)) >= 0) {
                if (ev < 1000000)
                    ev = ev * 10 + d;
                else
                    ev = 1000000;
                p++;
            }
            filc_atof_addexp(&exp10, ev, es);
        }
    }
    if (extra >= 0) {
        if (extra > 5 || (extra == 5 && (sticky || (sig & 1)))) {
            sig++;
            if (sig == 1000000000000000000ULL) {
                sig = 100000000000000000ULL;
                exp10++;
            }
        }
    }
    if (!nz)
        return neg ? -0.0 : 0.0;
    x = filc_atof_u2ld(sig);
    if (exp10 > 0)
        x *= filc_atof_p10(exp10);
    else if (exp10 < 0)
        x /= filc_atof_p10(-exp10);
    return filc_atof_finish(neg ? -x : x, 1);
}
#endif

