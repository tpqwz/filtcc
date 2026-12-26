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
extern void filc_xfer_caps(void *d, void *s, unsigned long n);

void *memcpy(void *d, const void *s, unsigned long n)
{
    unsigned char *dd = d;
    const unsigned char *ss = s;
    unsigned long i;
    for (i = 0; i < n; i++)
        dd[i] = ss[i];
    /* A byte copy does not move the capability stored beside a pointer. */
    filc_xfer_caps(d, (void *)s, n);
    return d;
}
#endif

#ifdef FILC_LIBC_memmove
extern void filc_xfer_caps(void *d, void *s, unsigned long n);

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
    filc_xfer_caps(d, (void *)s, n);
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

extern void filc_note_exit(int code);
extern void filc_run_fini(void);

void exit(int code)
{
    filc_note_exit(code);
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

/* Object name is short so the archive member stays within 16 bytes. */
#ifdef FILC_LIBC_realarr
extern void *filc_realloc(void *lower, void *ptr, unsigned long n);
extern int *__errno_location(void);
extern void filc_set_ret(void *lower);

void *reallocarray(void *p, unsigned long n, unsigned long s)
{
    if (n && s > (unsigned long)-1 / n) {
        *__errno_location() = 12;
        filc_set_ret(0);
        return 0;
    }
    return filc_realloc(p, p, n * s);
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

/* Same path walk and syscall as open. On this ABI the 64-bit name is
 * the large-file spelling of that call. */
int open64(const char *path, int flags, unsigned mode)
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

#ifdef FILC_LIBC_strnlen
unsigned long strnlen(const char *s, unsigned long n)
{
    unsigned long i;

    for (i = 0; i < n; i++) {
        if (s[i] == 0)
            return i;
    }
    return n;
}
#endif

#ifdef FILC_LIBC_strndup
extern void *filc_malloc(unsigned long n);

char *strndup(const char *s, unsigned long n)
{
    unsigned long m = 0;
    unsigned long i;
    char *d;

    while (m < n && s[m])
        m++;
    d = filc_malloc(m + 1);
    if (!d)
        return 0;
    for (i = 0; i < m; i++)
        d[i] = s[i];
    d[m] = 0;
    return d;
}
#endif

#ifdef FILC_LIBC_stpcpy
char *stpcpy(char *d, const char *s)
{
    for (;;) {
        char c = *s;

        *d = c;
        if (c == 0)
            return d;
        s++;
        d++;
    }
}
#endif

#ifdef FILC_LIBC_stpncpy
char *stpncpy(char *d, const char *s, unsigned long n)
{
    unsigned long i;

    for (i = 0; i < n; i++) {
        char c = s[i];

        d[i] = c;
        if (c == 0) {
            char *end = d + i;

            for (i++; i < n; i++)
                d[i] = 0;
            return end;
        }
    }
    return d + n;
}
#endif

#ifdef FILC_LIBC_memccpy
void *memccpy(void *d, const void *s, int c, unsigned long n)
{
    unsigned char *dd = d;
    const unsigned char *ss = s;
    unsigned char uc = (unsigned char)c;
    unsigned long i;

    for (i = 0; i < n; i++) {
        dd[i] = ss[i];
        if (ss[i] == uc)
            return dd + i + 1;
    }
    return 0;
}
#endif

#ifdef FILC_LIBC_bzero
void bzero(void *d, unsigned long n)
{
    unsigned char *p = d;
    unsigned long i;

    for (i = 0; i < n; i++)
        p[i] = 0;
}
#endif

/* Object name is short so the archive member stays within 16 bytes. */
#ifdef FILC_LIBC_exbzero
void explicit_bzero(void *d, unsigned long n)
{
    volatile unsigned char *p = d;
    unsigned long i;

    for (i = 0; i < n; i++)
        p[i] = 0;
}
#endif

#ifdef FILC_LIBC_bcopy
extern void filc_xfer_caps(void *d, void *s, unsigned long n);

void bcopy(const void *s, void *d, unsigned long n)
{
    unsigned char *dd = d;
    const unsigned char *ss = s;
    unsigned long i;

    if (dd == ss || n == 0)
        return;
    if (dd < ss) {
        for (i = 0; i < n; i++)
            dd[i] = ss[i];
    } else {
        for (i = n; i > 0; i--)
            dd[i - 1] = ss[i - 1];
    }
    filc_xfer_caps(d, (void *)s, n);
}
#endif

#ifdef FILC_LIBC_bcmp
int bcmp(const void *a, const void *b, unsigned long n)
{
    const unsigned char *aa = a;
    const unsigned char *bb = b;
    unsigned long i;

    for (i = 0; i < n; i++) {
        if (aa[i] != bb[i])
            return (int)aa[i] - (int)bb[i];
    }
    return 0;
}
#endif

#ifdef FILC_LIBC_index
char *index(const char *s, int c)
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

#ifdef FILC_LIBC_rindex
char *rindex(const char *s, int c)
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

#ifdef FILC_LIBC_mempcpy
extern void filc_xfer_caps(void *d, void *s, unsigned long n);

void *mempcpy(void *d, const void *s, unsigned long n)
{
    unsigned char *dd = d;
    const unsigned char *ss = s;
    unsigned long i;

    for (i = 0; i < n; i++)
        dd[i] = ss[i];
    filc_xfer_caps(d, (void *)s, n);
    return dd + n;
}
#endif

#ifdef FILC_LIBC_strchrnul
char *strchrnul(const char *s, int c)
{
    char ch = (char)c;

    for (;;) {
        if (*s == ch || *s == 0)
            return (char *)s;
        s++;
    }
}
#endif

#ifdef FILC_LIBC_strsep
char *strsep(char **sp, const char *delim)
{
    char *s;
    char *tok;
    char c;

    s = *sp;
    if (!s)
        return 0;
    tok = s;
    for (;;) {
        const char *d;

        c = *s;
        if (c == 0) {
            *sp = 0;
            return tok;
        }
        for (d = delim; *d; d++) {
            if (*d == c) {
                *s = 0;
                *sp = s + 1;
                return tok;
            }
        }
        s++;
    }
}
#endif

#ifdef FILC_LIBC_strlcpy
unsigned long strlcpy(char *d, const char *s, unsigned long n)
{
    unsigned long len = 0;
    unsigned long k;
    unsigned long c;

    while (s[len])
        len++;
    if (n == 0)
        return len;
    c = len < n - 1 ? len : n - 1;
    for (k = 0; k < c; k++)
        d[k] = s[k];
    d[c] = 0;
    return len;
}
#endif

#ifdef FILC_LIBC_strlcat
unsigned long strlcat(char *d, const char *s, unsigned long n)
{
    unsigned long dlen = 0;
    unsigned long slen = 0;
    unsigned long room;
    unsigned long k;

    while (dlen < n && d[dlen])
        dlen++;
    while (s[slen])
        slen++;
    if (dlen >= n)
        return dlen + slen;
    room = n - dlen - 1;
    k = 0;
    while (k < room && s[k]) {
        d[dlen + k] = s[k];
        k++;
    }
    d[dlen + k] = 0;
    return dlen + slen;
}
#endif

#ifdef FILC_LIBC_wcsnlen
unsigned long wcsnlen(const int *s, unsigned long n)
{
    unsigned long i;

    for (i = 0; i < n; i++) {
        if (s[i] == 0)
            return i;
    }
    return n;
}
#endif

#ifdef FILC_LIBC_wcsdup
extern void *filc_malloc(unsigned long n);

int *wcsdup(const int *s)
{
    unsigned long n = 0;
    unsigned long i;
    int *d;

    while (s[n])
        n++;
    d = filc_malloc((n + 1) * 4);
    if (!d)
        return 0;
    for (i = 0; i <= n; i++)
        d[i] = s[i];
    return d;
}
#endif

#ifdef FILC_LIBC_wcpcpy
int *wcpcpy(int *d, const int *s)
{
    for (;;) {
        int c = *s;

        *d = c;
        if (c == 0)
            return d;
        s++;
        d++;
    }
}
#endif

#ifdef FILC_LIBC_wcpncpy
int *wcpncpy(int *d, const int *s, unsigned long n)
{
    unsigned long i;

    for (i = 0; i < n; i++) {
        int c = s[i];

        d[i] = c;
        if (c == 0) {
            int *end = d + i;

            for (i++; i < n; i++)
                d[i] = 0;
            return end;
        }
    }
    return d + n;
}
#endif

#ifdef FILC_LIBC_memrchr
void *memrchr(const void *s, int c, unsigned long n)
{
    const unsigned char *p = s;
    unsigned char uc = (unsigned char)c;

    if (n == 0)
        return 0;
    p += n;
    while (n) {
        n--;
        p--;
        if (*p == uc)
            return (void *)p;
    }
    return 0;
}
#endif

#ifdef FILC_LIBC_rawmemchr
void *rawmemchr(const void *s, int c)
{
    const unsigned char *p = s;
    unsigned char uc = (unsigned char)c;

    for (;;) {
        if (*p == uc)
            return (void *)p;
        p++;
    }
}
#endif

#ifdef FILC_LIBC_memfrob
void *memfrob(void *s, unsigned long n)
{
    unsigned char *p = s;
    unsigned long i;

    for (i = 0; i < n; i++)
        p[i] ^= 42;
    return s;
}
#endif

#ifdef FILC_LIBC_strverscmp
static int filc_digrun(const unsigned char *s)
{
    int n = 0;

    while (s[n] >= '0' && s[n] <= '9')
        n++;
    return n;
}

static int filc_zerorun(const unsigned char *s)
{
    int n = 0;

    while (s[n] == '0')
        n++;
    return n;
}

/* GNU order. A longer digit run is greater. A longer run of leading
 * zeros is smaller. Other differences are the unsigned byte gap. */
int strverscmp(const char *a, const char *b)
{
    const unsigned char *p = (const unsigned char *)a;
    const unsigned char *q = (const unsigned char *)b;
    int state = 0;
    int da, db, la, lb;

    while (*p && *p == *q) {
        if (*p >= '0' && *p <= '9') {
            if (*p == '0' && state != 2)
                state = 1;
            else
                state = 2;
        } else
            state = 0;
        p++;
        q++;
    }
    da = *p >= '0' && *p <= '9';
    db = *q >= '0' && *q <= '9';
    if (state == 0 && da && db) {
        if ((*p == '0') != (*q == '0'))
            return (int)*p - (int)*q;
        la = filc_digrun(p);
        lb = filc_digrun(q);
        if (la != lb)
            return la < lb ? -1 : 1;
        return (int)*p - (int)*q;
    }
    if (state == 2 && (da || db)) {
        la = filc_digrun(p);
        lb = filc_digrun(q);
        if (la != lb)
            return la < lb ? -1 : 1;
        return (int)*p - (int)*q;
    }
    if (state == 1) {
        if (da && db)
            return (int)*p - (int)*q;
        la = filc_zerorun(p);
        lb = filc_zerorun(q);
        if (la != lb)
            return la > lb ? -1 : 1;
    }
    return (int)*p - (int)*q;
}
#endif

#ifdef FILC_LIBC_swab
void swab(const void *from, void *to, long n)
{
    const unsigned char *s = from;
    unsigned char *d = to;

    while (n > 1) {
        unsigned char a = s[0];
        unsigned char b = s[1];

        d[0] = b;
        d[1] = a;
        s += 2;
        d += 2;
        n -= 2;
    }
}
#endif

#ifdef FILC_LIBC_basename
static char filc_dot[2];

static char *filc_dot_ret(void)
{
    filc_dot[0] = '.';
    filc_dot[1] = 0;
    return filc_dot;
}

/* POSIX basename. A null or empty path returns "." and is not written.
 * Trailing slashes are stripped. A path of only slashes stays "/". */
char *basename(char *path)
{
    char *end;
    char *start;

    if (!path || path[0] == 0)
        return filc_dot_ret();
    end = path;
    while (*end)
        end++;
    while (end > path && end[-1] == '/')
        end--;
    if (end == path) {
        path[0] = '/';
        path[1] = 0;
        return path;
    }
    *end = 0;
    start = end;
    while (start > path && start[-1] != '/')
        start--;
    return start;
}
#endif

#ifdef FILC_LIBC_dirname
static char filc_dot[2];

static char *filc_dot_ret(void)
{
    filc_dot[0] = '.';
    filc_dot[1] = 0;
    return filc_dot;
}

/* POSIX dirname. A null or empty path returns ".". Slashes left in
 * front of the final component collapse, so "a//b" becomes "a". */
char *dirname(char *path)
{
    char *end;

    if (!path || path[0] == 0)
        return filc_dot_ret();
    end = path;
    while (*end)
        end++;
    while (end > path && end[-1] == '/')
        end--;
    if (end == path) {
        path[0] = '/';
        path[1] = 0;
        return path;
    }
    while (end > path && end[-1] != '/')
        end--;
    if (end == path)
        return filc_dot_ret();
    while (end > path && end[-1] == '/')
        end--;
    if (end == path) {
        path[0] = '/';
        path[1] = 0;
        return path;
    }
    *end = 0;
    return path;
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

char *filc_errstr(int err)
{
    if ((unsigned)err < sizeof filc_err_text / sizeof filc_err_text[0]) {
        const char *s = filc_err_text[err];
        if (s)
            return (char *)s;
    }
    return filc_err_unknown(err);
}

char *strerror(int err)
{
    return filc_errstr(err);
}

/* The locale pointer is not read. The text is the same as strerror. */
char *strerror_l(int err, void *loc)
{
    (void)loc;
    return filc_errstr(err);
}

static int filc_err_known(int err)
{
    return (unsigned)err < sizeof filc_err_text / sizeof filc_err_text[0]
        && filc_err_text[err] != 0;
}

/* XPG strerror_r. A length of zero does not write. Errno stays unchanged.
 * strerror_r is the same function. The header may rename a call to
 * __xpg_strerror_r; both symbols stay. */
static int filc_strerror_r(int err, char *buf, unsigned long n)
{
    const char *s;
    unsigned long i, len;
    int known;
    char *b;
    char sink;

    known = filc_err_known(err);
    if (n) {
        b = buf;
        for (i = 0; i < n; i++) {
            sink = b[i];
            b[i] = sink;
        }
    }
    if (n == 0)
        return known ? 34 : 22;
    s = filc_errstr(err);
    len = 0;
    while (s[len])
        len++;
    if (len + 1 <= n) {
        for (i = 0; i < len; i++)
            buf[i] = s[i];
        buf[len] = 0;
        return known ? 0 : 22;
    }
    for (i = 0; i + 1 < n; i++)
        buf[i] = s[i];
    buf[n - 1] = 0;
    return known ? 34 : 22;
}

int __xpg_strerror_r(int err, char *buf, unsigned long n)
{
    return filc_strerror_r(err, buf, n);
}

int strerror_r(int err, char *buf, unsigned long n)
{
    return filc_strerror_r(err, buf, n);
}

#include <stdarg.h>

extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);
extern int *__errno_location(void);
extern void filc_note_exit(int code);
extern void filc_run_fini(void);
extern void filc_prog_copy(char *dst, int n);

static void filc_wr(const char *s, int n)
{
    if (s && n > 0)
        filc_syscall(1, 2, (long)s, n, 0, 0, 0);
}

static void filc_wrs(const char *s)
{
    int n = 0;

    if (!s)
        s = "(null)";
    while (s[n])
        n++;
    filc_wr(s, n);
}

static void filc_wrd(int v)
{
    char buf[16];
    unsigned u;
    int i = 0;
    int j;

    if (v < 0) {
        filc_wr("-", 1);
        u = 0u - (unsigned)v;
    } else
        u = (unsigned)v;
    if (!u)
        buf[i++] = '0';
    while (u) {
        buf[i++] = (char)('0' + u % 10);
        u /= 10;
    }
    for (j = i - 1; j >= 0; j--)
        filc_wr(buf + j, 1);
}

static void filc_wfmt(const char *fmt, va_list ap)
{
    while (fmt && *fmt) {
        if (*fmt != '%') {
            filc_wr(fmt, 1);
            fmt++;
            continue;
        }
        fmt++;
        if (*fmt == 0)
            break;
        if (*fmt == '%')
            filc_wr("%", 1);
        else if (*fmt == 's')
            filc_wrs(va_arg(ap, char *));
        else if (*fmt == 'd')
            filc_wrd(va_arg(ap, int));
        else if (*fmt == 'c') {
            char c = (char)va_arg(ap, int);

            filc_wr(&c, 1);
        } else
            filc_wr(fmt, 1);
        fmt++;
    }
}

static void filc_wprog(void)
{
    char name[128];
    int n = 0;

    filc_prog_copy(name, 128);
    while (name[n])
        n++;
    if (n)
        filc_wr(name, n);
    else
        filc_wr("filc", 4);
    filc_wr(": ", 2);
}

/* warn prints prog, the format, and strerror. warnx stops before strerror.
 * A null format skips the format text. err and errx then call exit. */
static void filc_vwarn(int with_err, const char *fmt, va_list ap)
{
    int err = *__errno_location();

    filc_wprog();
    if (fmt) {
        filc_wfmt(fmt, ap);
        if (with_err)
            filc_wr(": ", 2);
    }
    if (with_err)
        filc_wrs(filc_errstr(err));
    filc_wr("\n", 1);
}

static void filc_err_exit(int status)
{
    filc_note_exit(status);
    filc_run_fini();
    filc_syscall(231, status, 0, 0, 0, 0, 0);
    for (;;)
        ;
}

void vwarn(const char *fmt, va_list ap)
{
    filc_vwarn(1, fmt, ap);
}

void vwarnx(const char *fmt, va_list ap)
{
    filc_vwarn(0, fmt, ap);
}

void verr(int status, const char *fmt, va_list ap)
{
    filc_vwarn(1, fmt, ap);
    filc_err_exit(status);
}

void verrx(int status, const char *fmt, va_list ap)
{
    filc_vwarn(0, fmt, ap);
    filc_err_exit(status);
}

void warn(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    filc_vwarn(1, fmt, ap);
    va_end(ap);
}

void warnx(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    filc_vwarn(0, fmt, ap);
    va_end(ap);
}

void err(int status, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    filc_vwarn(1, fmt, ap);
    va_end(ap);
    filc_err_exit(status);
}

void errx(int status, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    filc_vwarn(0, fmt, ap);
    va_end(ap);
    filc_err_exit(status);
}
#endif

#ifdef FILC_LIBC_strcoll
/* This libc has no locale. Collation is unsigned byte order.
 * The locale pointer is not read. */
static int filc_strcoll(const char *a, const char *b)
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

int strcoll(const char *a, const char *b)
{
    return filc_strcoll(a, b);
}

int strcoll_l(const char *a, const char *b, void *loc)
{
    (void)loc;
    return filc_strcoll(a, b);
}
#endif

#ifdef FILC_LIBC_strxfrm
/* This libc has no locale. The transform is a copy. n == 0 does not
 * touch dest. A count above the length writes the NUL and stops. A
 * shorter count copies that many bytes and no NUL. The locale pointer
 * is not read. */
static unsigned long filc_strxfrm(char *dest, const char *src, unsigned long n)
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

unsigned long strxfrm(char *dest, const char *src, unsigned long n)
{
    return filc_strxfrm(dest, src, n);
}

unsigned long strxfrm_l(char *dest, const char *src, unsigned long n, void *loc)
{
    (void)loc;
    return filc_strxfrm(dest, src, n);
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

#if defined(FILC_LIBC_strtol) || defined(FILC_LIBC_strtol_l)
/* Bases 0 and 2..36. A 0x prefix counts only when a hex digit
 * follows. No conversion leaves errno alone. An unsupported base
 * sets errno to 22 and does not write endptr. Overflow sets errno
 * to 34 and still consumes every digit. strtol_l does not read the
 * locale pointer. */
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

static long filc_strtol(const char *s, char **end, int base)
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

#ifdef FILC_LIBC_strtol
long strtol(const char *s, char **end, int base)
{
    return filc_strtol(s, end, base);
}
#endif

#ifdef FILC_LIBC_strtol_l
long strtol_l(const char *s, char **end, int base, void *loc)
{
    (void)loc;
    return filc_strtol(s, end, base);
}
#endif
#endif

#if defined(FILC_LIBC_strtoul) || defined(FILC_LIBC_strtoul_l)
/* Same subject as strtol. A minus sign wraps in unsigned arithmetic.
 * Overflow is ULONG_MAX for either sign. strtoul_l does not read the
 * locale pointer. */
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

static unsigned long filc_strtoul(const char *s, char **end, int base)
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

#ifdef FILC_LIBC_strtoul
unsigned long strtoul(const char *s, char **end, int base)
{
    return filc_strtoul(s, end, base);
}
#endif

#ifdef FILC_LIBC_strtoul_l
unsigned long strtoul_l(const char *s, char **end, int base, void *loc)
{
    (void)loc;
    return filc_strtoul(s, end, base);
}
#endif
#endif

#if defined(FILC_LIBC_strtoll) || defined(FILC_LIBC_strtoll_l)
/* Same subject as strtol. The range is long long. strtoll_l does not
 * read the locale pointer. */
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

static long long filc_strtoll(const char *s, char **end, int base)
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

#ifdef FILC_LIBC_strtoll
long long strtoll(const char *s, char **end, int base)
{
    return filc_strtoll(s, end, base);
}
#endif

#ifdef FILC_LIBC_strtoll_l
long long strtoll_l(const char *s, char **end, int base, void *loc)
{
    (void)loc;
    return filc_strtoll(s, end, base);
}
#endif
#endif

#if defined(FILC_LIBC_strtoull) || defined(FILC_LIBC_strtoull_l)
/* Same subject as strtoul. The range is unsigned long long.
 * strtoull_l does not read the locale pointer. */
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

static unsigned long long filc_strtoull(const char *s, char **end, int base)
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

#ifdef FILC_LIBC_strtoull
unsigned long long strtoull(const char *s, char **end, int base)
{
    return filc_strtoull(s, end, base);
}
#endif

#ifdef FILC_LIBC_strtoull_l
unsigned long long strtoull_l(const char *s, char **end, int base, void *loc)
{
    (void)loc;
    return filc_strtoull(s, end, base);
}
#endif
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

#if defined(FILC_LIBC_atof) || defined(FILC_LIBC_strtod) || defined(FILC_LIBC_strtof) || defined(FILC_LIBC_strtold) || defined(FILC_LIBC_strtod_l) || defined(FILC_LIBC_strtof_l) || defined(FILC_LIBC_strtold_l) || defined(FILC_LIBC_c99)
#if defined(FILC_LIBC_strtold) || defined(FILC_LIBC_strtold_l) || defined(FILC_LIBC_c99)
#define FILC_ATOF_LD 1
#endif
/* Decimal and hex subject, plus inf and nan. strtod, strtof, and
 * strtold store the end. No conversion stores the original pointer.
 * Overflow and inexact underflow set errno to 34. A float rounds
 * from long double. Decimal strtold scales a 192-bit integer so a
 * power of ten near the top of the range rounds once. */
extern int *__errno_location(void);

static void filc_atof_end(const char **ep, const char *p)
{
    if (ep)
        *ep = p;
}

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

static void filc_atof_ld_put(long double *out, unsigned long long mant, unsigned exp)
{
    union { long double x; unsigned char b[16]; } u;
    int i;

    u.x = 0;
    for (i = 0; i < 8; i++)
        u.b[i] = (unsigned char)(mant >> (8 * i));
    u.b[8] = (unsigned char)exp;
    u.b[9] = (unsigned char)(exp >> 8);
    *out = u.x;
}

static int filc_atof_ld_exp(long double x)
{
    union { long double x; unsigned char b[16]; } u;

    u.x = x;
    return (int)u.b[8] | ((int)u.b[9] << 8);
}

static double filc_atof_bits_ret(float *fout, long double *ldout,
    unsigned long long db, unsigned fb, unsigned long long lm, unsigned le)
{
    union { unsigned u; float f; } u;

    if (ldout) {
        filc_atof_ld_put(ldout, lm, le);
        return 0;
    }
    if (!fout)
        return filc_atof_dbl(db);
    u.u = fb;
    *fout = u.f;
    return 0;
}

static double filc_atof_ld_ret(float *fout, long double *ldout, long double x,
    int nz, int inexact)
{
    float f;
    unsigned b;
    int exp;
    union { unsigned u; float f; } u;

    if (ldout) {
        *ldout = x;
        if (nz) {
            exp = filc_atof_ld_exp(x) & 0x7fff;
            /* inexact > 1: still tiny after full-precision rounding, even if the stored exponent is 1. */
            if (exp == 0x7fff || x == 0.0L || inexact > 1 || (exp == 0 && inexact))
                *__errno_location() = 34;
        }
        return 0;
    }
    if (!fout)
        return filc_atof_finish(x, nz);
    f = (float)x;
    if (nz) {
        u.f = f;
        b = u.u;
        exp = (int)((b >> 23) & 0xff);
        if (exp == 0xff || f == 0.0f
            || (exp == 0 && (long double)f != x && (long double)f != -x))
            *__errno_location() = 34;
    }
    *fout = f;
    return 0;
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

#ifdef FILC_ATOF_LD
/* 192-bit integer, value = words * 2^bexp. Bit 191 is the integer bit. */
struct filc_atof_w {
    unsigned long long z0, z1, z2;
    int sticky;
    int bexp;
};

static int filc_atof_topbit(unsigned long long x)
{
    int n = 0;

    if (x == 0)
        return -1;
    if (x >> 32) { n += 32; x >>= 32; }
    if (x >> 16) { n += 16; x >>= 16; }
    if (x >> 8) { n += 8; x >>= 8; }
    if (x >> 4) { n += 4; x >>= 4; }
    if (x >> 2) { n += 2; x >>= 2; }
    if (x >> 1)
        n += 1;
    return n;
}

static int filc_atof_wtop(struct filc_atof_w *w)
{
    if (w->z2)
        return 128 + filc_atof_topbit(w->z2);
    if (w->z1)
        return 64 + filc_atof_topbit(w->z1);
    if (w->z0)
        return filc_atof_topbit(w->z0);
    return -1;
}

static void filc_atof_wshl(struct filc_atof_w *w, int s)
{
    if (s <= 0)
        return;
    if (s >= 192) {
        w->z0 = w->z1 = w->z2 = 0;
        return;
    }
    if (s >= 128) {
        w->z2 = w->z0 << (s - 128);
        w->z1 = 0;
        w->z0 = 0;
    } else if (s >= 64) {
        w->z2 = (w->z1 << (s - 64)) | (s == 64 ? 0 : w->z0 >> (128 - s));
        w->z1 = w->z0 << (s - 64);
        w->z0 = 0;
    } else {
        w->z2 = (w->z2 << s) | (w->z1 >> (64 - s));
        w->z1 = (w->z1 << s) | (w->z0 >> (64 - s));
        w->z0 <<= s;
    }
}

static void filc_atof_wshr(struct filc_atof_w *w, int s)
{
    unsigned long long drop = 0;

    if (s <= 0)
        return;
    if (s >= 192) {
        if (w->z0 | w->z1 | w->z2)
            w->sticky = 1;
        w->z0 = w->z1 = w->z2 = 0;
        return;
    }
    if (s == 128) {
        if (w->z0 | w->z1)
            w->sticky = 1;
        w->z0 = w->z2;
        w->z1 = 0;
        w->z2 = 0;
        return;
    }
    if (s == 64) {
        if (w->z0)
            w->sticky = 1;
        w->z0 = w->z1;
        w->z1 = w->z2;
        w->z2 = 0;
        return;
    }
    if (s > 128) {
        drop = w->z0 | w->z1 | (w->z2 & ((1ULL << (s - 128)) - 1));
        w->z0 = w->z2 >> (s - 128);
        w->z1 = 0;
        w->z2 = 0;
    } else if (s > 64) {
        drop = w->z0 | (w->z1 & ((1ULL << (s - 64)) - 1));
        w->z0 = (w->z1 >> (s - 64)) | (w->z2 << (128 - s));
        w->z1 = w->z2 >> (s - 64);
        w->z2 = 0;
    } else {
        drop = w->z0 & ((1ULL << s) - 1);
        w->z0 = (w->z0 >> s) | (w->z1 << (64 - s));
        w->z1 = (w->z1 >> s) | (w->z2 << (64 - s));
        w->z2 >>= s;
    }
    if (drop)
        w->sticky = 1;
}

static void filc_atof_wnorm(struct filc_atof_w *w)
{
    int t = filc_atof_wtop(w);

    if (t < 0)
        return;
    if (t < 191) {
        filc_atof_wshl(w, 191 - t);
        w->bexp -= 191 - t;
    } else if (t > 191) {
        filc_atof_wshr(w, t - 191);
        w->bexp += t - 191;
    }
}

static void filc_atof_mul64(unsigned long long a, unsigned long long b,
    unsigned long long *hi, unsigned long long *lo)
{
    unsigned long long a0 = (unsigned)a, a1 = a >> 32;
    unsigned long long b0 = (unsigned)b, b1 = b >> 32;
    unsigned long long p0 = a0 * b0;
    unsigned long long p1 = a0 * b1;
    unsigned long long p2 = a1 * b0;
    unsigned long long p3 = a1 * b1;
    unsigned long long c;

    *lo = p0;
    *hi = p3;
    c = *lo + (p1 << 32);
    *hi += (p1 >> 32) + (c < *lo);
    *lo = c;
    c = *lo + (p2 << 32);
    *hi += (p2 >> 32) + (c < *lo);
    *lo = c;
}

static void filc_atof_wround(struct filc_atof_w *w, int neg,
    unsigned long long *mant, unsigned *exp, int *inexact)
{
    unsigned long long m;
    int e, rnd, st, s, k;

    filc_atof_wnorm(w);
    if (w->z2 == 0 && w->z1 == 0 && w->z0 == 0) {
        *mant = 0;
        *exp = neg ? 0x8000u : 0;
        *inexact = w->sticky;
        return;
    }
    /* Biased exponent while bit 191 stays at mantissa bit 63. */
    e = w->bexp + 16574;
    if (e >= 0x7fff) {
        *mant = 0x8000000000000000ULL;
        *exp = neg ? 0xffffu : 0x7fffu;
        *inexact = 1;
        return;
    }
    if (e > 0) {
        m = w->z2;
        rnd = (int)(w->z1 >> 63);
        st = w->sticky || w->z0 || (w->z1 & 0x7fffffffffffffffULL);
        *inexact = w->sticky || w->z0 || w->z1;
        if (rnd && (st || (m & 1))) {
            m++;
            if (m == 0) {
                m = 0x8000000000000000ULL;
                e++;
            }
        }
        if (e >= 0x7fff) {
            *mant = 0x8000000000000000ULL;
            *exp = neg ? 0xffffu : 0x7fffu;
            return;
        }
        *mant = m;
        *exp = (unsigned)e;
        if (neg)
            *exp |= 0x8000u;
        return;
    }
    /* Shift onto the subnormal grid once. Rounding at the normal width first is a second round. */
    s = 129 - e;
    st = w->sticky || w->z0 || w->z1;
    if (s > 192) {
        m = 0;
        rnd = 0;
        st = st || w->z2;
    } else if (s == 192) {
        m = 0;
        rnd = (int)(w->z2 >> 63);
        st = st || (w->z2 & 0x7fffffffffffffffULL);
    } else {
        k = s - 128;
        m = w->z2 >> k;
        rnd = (int)((w->z2 >> (k - 1)) & 1);
        if (k > 1)
            st = st || (w->z2 & ((1ULL << (k - 1)) - 1));
    }
    /* Tininess is after rounding at normal precision. A 1-bit shift of an
       all-ones significand that carries out is the minimum normal, not
       underflow. The same significand with nothing below it stays tiny, and
       the subnormal round-up still delivers that normal. */
    {
        int tiny = 1;

        if (s == 129 && w->z2 == ~0ULL) {
            int nrnd = (int)(w->z1 >> 63);
            int nst = w->sticky || w->z0 || (w->z1 & 0x7fffffffffffffffULL);

            if (nrnd && (nst || (w->z2 & 1)))
                tiny = 0;
        }
        *inexact = (rnd || st) ? (tiny ? 2 : 1) : 0;
    }
    if (rnd && (st || (m & 1)))
        m++;
    if (m & 0x8000000000000000ULL) {
        *mant = m;
        *exp = 1;
    } else {
        *mant = m;
        *exp = 0;
    }
    if (neg)
        *exp |= 0x8000u;
}

/* Exact integer *10+digit. Returns 0 and leaves w alone when the product
   does not fit in 192 bits. */
static int filc_atof_wdig(struct filc_atof_w *w, int d)
{
    unsigned long long c0, n0, c1, n1, c2, n2;
    unsigned long long s0, s1, s2, k1, k2, extra, k0;

    filc_atof_mul64(w->z0, 10, &c0, &n0);
    filc_atof_mul64(w->z1, 10, &c1, &n1);
    filc_atof_mul64(w->z2, 10, &c2, &n2);
    s1 = n1 + c0;
    k1 = s1 < n1;
    s2 = n2 + c1;
    k2 = s2 < n2;
    s2 += k1;
    k2 += s2 < k1;
    extra = c2 + k2;
    if (extra)
        return 0;
    s0 = n0 + (unsigned long long)d;
    k0 = s0 < n0;
    if (k0) {
        unsigned long long t1 = s1 + 1;
        unsigned long long c = t1 < s1;

        if (c) {
            unsigned long long t2 = s2 + 1;
            if (t2 < s2)
                return 0;
            s2 = t2;
        }
        s1 = t1;
    }
    w->z0 = s0;
    w->z1 = s1;
    w->z2 = s2;
    return 1;
}

/* Multiply by 10^k, k in 1..9. Same sticky rule as repeated *10: bits
 * shifted out of the 192-bit window set sticky. One step replaces k
 * calls, which matters because -filc checks every limb update. */
static void filc_atof_wmulk(struct filc_atof_w *w, unsigned long long m)
{
    unsigned long long c0, n0, c1, n1, c2, n2;
    unsigned long long s1, s2, k1, k2, extra;
    int sh;

    filc_atof_mul64(w->z0, m, &c0, &n0);
    filc_atof_mul64(w->z1, m, &c1, &n1);
    filc_atof_mul64(w->z2, m, &c2, &n2);
    s1 = n1 + c0;
    k1 = s1 < n1;
    s2 = n2 + c1;
    k2 = s2 < n2;
    s2 += k1;
    k2 += s2 < k1;
    n1 = s1;
    n2 = s2;
    extra = c2 + k2;
    sh = 0;
    while (extra) {
        if (n0 & 1)
            w->sticky = 1;
        n0 = (n0 >> 1) | (n1 << 63);
        n1 = (n1 >> 1) | (n2 << 63);
        n2 = (n2 >> 1) | (extra << 63);
        extra >>= 1;
        sh++;
    }
    w->z0 = n0;
    w->z1 = n1;
    w->z2 = n2;
    w->bexp += sh;
    filc_atof_wnorm(w);
}

/* Divide by m, 1 < m <= 10^9. m fits in 32 bits, so each 32-bit
 * limb step keeps the remainder below m and the dividend inside 64 bits. */
static void filc_atof_wdivk(struct filc_atof_w *w, unsigned m)
{
    unsigned part[6];
    unsigned long long r, cur;
    int i;

    r = 0;
    part[5] = (unsigned)(w->z2 >> 32);
    part[4] = (unsigned)w->z2;
    part[3] = (unsigned)(w->z1 >> 32);
    part[2] = (unsigned)w->z1;
    part[1] = (unsigned)(w->z0 >> 32);
    part[0] = (unsigned)w->z0;
    for (i = 5; i >= 0; i--) {
        cur = (r << 32) | part[i];
        part[i] = (unsigned)(cur / m);
        r = cur % m;
    }
    w->z2 = ((unsigned long long)part[5] << 32) | part[4];
    w->z1 = ((unsigned long long)part[3] << 32) | part[2];
    w->z0 = ((unsigned long long)part[1] << 32) | part[0];
    if (r)
        w->sticky = 1;
    filc_atof_wnorm(w);
}

static void filc_atof_wscale(struct filc_atof_w *w, int exp10, int neg,
    unsigned long long *mant, unsigned *exp, int *inexact)
{
    int n;
    unsigned long long chunk;

    filc_atof_wnorm(w);
    n = exp10 < 0 ? -exp10 : exp10;
    /* Scale by 10^9 at a time. A long double exponent near 4932 used
     * to take thousands of *10 or /10 steps, and libc_strtold_ok nostd
     * then ran past the test runner timeout on a slower CPU. */
    while (n >= 9) {
        if (exp10 > 0)
            filc_atof_wmulk(w, 1000000000ULL);
        else
            filc_atof_wdivk(w, 1000000000U);
        n -= 9;
    }
    chunk = 1;
    while (n--)
        chunk *= 10;
    if (chunk > 1) {
        if (exp10 > 0)
            filc_atof_wmulk(w, chunk);
        else
            filc_atof_wdivk(w, (unsigned)chunk);
    }
    filc_atof_wround(w, neg, mant, exp, inexact);
}

/* h * 2^bexp, with hx the next hex digit and hs the rest. One round. */
static void filc_atof_ld2(unsigned long long h, int bexp, int hx, int hs,
    int neg, unsigned long long *mant, unsigned *exp, int *inexact)
{
    unsigned long long m, dropped;
    int t, s, e, sh, rnd, st, tiny;

    *inexact = 0;
    if (h == 0) {
        *mant = 0;
        *exp = neg ? 0x8000u : 0;
        return;
    }
    t = filc_atof_topbit(h);
    s = 63 - t;
    m = h << s;
    rnd = 0;
    st = 0;
    if (hx >= 0 && s >= 4) {
        m |= (unsigned long long)hx << (s - 4);
        st = hs;
    } else if (hx >= 0 && s == 0) {
        rnd = (hx >> 3) & 1;
        st = hs || (hx & 7);
    } else if (hx >= 0) {
        int dropn = 4 - s;

        m |= (unsigned long long)hx >> dropn;
        dropped = (unsigned long long)hx & ((1ULL << dropn) - 1);
        rnd = (int)((dropped >> (dropn - 1)) & 1);
        st = hs || (dropn > 1 && (dropped & ((1ULL << (dropn - 1)) - 1)));
    }
    e = bexp - s + 16446;
    if (e >= 0x7fff) {
        *mant = 0x8000000000000000ULL;
        *exp = neg ? 0xffffu : 0x7fffu;
        *inexact = 1;
        return;
    }
    if (e > 0) {
        if (rnd && (st || (m & 1))) {
            m++;
            if (m == 0) {
                m = 0x8000000000000000ULL;
                e++;
            }
        }
        *inexact = rnd || st;
        if (e >= 0x7fff) {
            *mant = 0x8000000000000000ULL;
            *exp = neg ? 0xffffu : 0x7fffu;
            return;
        }
        *mant = m;
        *exp = (unsigned)e;
        if (neg)
            *exp |= 0x8000u;
        return;
    }
    sh = 1 - e;
    /* Same tininess rule as the decimal path: only a 1-bit shift can land
       on the minimum normal, and a carry at full precision is not tiny. */
    tiny = 1;
    if (sh == 1 && rnd && (st || (m & 1)) && m == ~0ULL)
        tiny = 0;
    if (sh >= 64) {
        if (sh == 64) {
            int rnd2 = (int)(m >> 63);
            int st2 = st || rnd || (m & 0x7fffffffffffffffULL);

            m = 0;
            *inexact = (rnd2 || st2) ? 2 : 0;
            if (rnd2 && (st2 || (m & 1)))
                m = 1;
        } else {
            *inexact = (st || rnd || m) ? 2 : 0;
            m = 0;
        }
    } else {
        int rnd2, st2;

        dropped = m & ((1ULL << sh) - 1);
        rnd2 = (int)((dropped >> (sh - 1)) & 1);
        st2 = st || rnd || (sh > 1 && (dropped & ((1ULL << (sh - 1)) - 1)));
        m >>= sh;
        *inexact = (rnd2 || st2) ? (tiny ? 2 : 1) : 0;
        if (rnd2 && (st2 || (m & 1)))
            m++;
    }
    if (m & 0x8000000000000000ULL) {
        *mant = m;
        *exp = 1;
    } else {
        *mant = m;
        *exp = 0;
    }
    if (neg)
        *exp |= 0x8000u;
}
#endif

static double filc_atof_conv(const char *s, const char **ep, float *fout,
    long double *ldout)
{
    const char *start;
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
#ifdef FILC_ATOF_LD
    struct filc_atof_w dw;
    int dw_exp = 0;
#endif

    start = s;
    p = s;
    while (filc_atof_sp((unsigned char)*p))
        p++;
    if (*p == '+' || *p == '-') {
        neg = *p == '-';
        p++;
    }
    if (filc_atof_word(p, 'i', 'n', 'f')) {
        const char *e = p + 3;
        if (filc_atof_word(e, 'i', 'n', 'i')
            && filc_atof_fold((unsigned char)e[3]) == 't'
            && filc_atof_fold((unsigned char)e[4]) == 'y')
            e += 5;
        filc_atof_end(ep, e);
        return filc_atof_bits_ret(fout, ldout,
            neg ? 0xfff0000000000000ULL : 0x7ff0000000000000ULL,
            neg ? 0xff800000u : 0x7f800000u,
            0x8000000000000000ULL,
            neg ? 0xffffu : 0x7fffu);
    }
    if (filc_atof_word(p, 'n', 'a', 'n')) {
        unsigned long long pay = 0;
        unsigned long long b;
        unsigned long long lm;
        unsigned fb;
        unsigned le;
        p += 3;
        if (*p == '(') {
            const char *q = p + 1;
            const char *r = q;
            while (*r && *r != ')')
                r++;
            if (*r == ')') {
                pay = filc_atof_pay(q, r);
                p = r + 1;
            }
        }
        b = 0x7ff8000000000000ULL | (pay & 0x7ffffffffffffULL);
        fb = 0x7fc00000u | (unsigned)(pay & 0x3fffffULL);
        lm = 0xc000000000000000ULL | (pay & 0x3fffffffffffffffULL);
        le = 0x7fff;
        if (neg) {
            b |= 0x8000000000000000ULL;
            fb |= 0x80000000u;
            le = 0xffff;
        }
        filc_atof_end(ep, p);
        return filc_atof_bits_ret(fout, ldout, b, fb, lm, le);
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
            if (!nz) {
                filc_atof_end(ep, p);
                return filc_atof_bits_ret(fout, ldout,
                    neg ? 0x8000000000000000ULL : 0,
                    neg ? 0x80000000u : 0,
                    0,
                    neg ? 0x8000u : 0);
            }
#ifdef FILC_ATOF_LD
            if (ldout) {
                unsigned long long lm;
                unsigned le;
                int inexact = 0;
                long double y;

                filc_atof_ld2(h, bexp, hx, hs, neg, &lm, &le, &inexact);
                filc_atof_ld_put(&y, lm, le);
                filc_atof_end(ep, p);
                return filc_atof_ld_ret(fout, ldout, y, 1, inexact);
            }
#endif
            if (hx >= 0) {
                if (hx > 8 || (hx == 8 && (hs || (h & 1)))) {
                    h++;
                    if (h == 0) {
                        h = 1;
                        bexp += 64;
                    }
                }
            }
            x = filc_atof_u2ld(h) * filc_atof_p2(bexp);
            filc_atof_end(ep, p);
            return filc_atof_ld_ret(fout, ldout, neg ? -x : x, 1, 1);
        }
    }
    sig = 0;
#ifdef FILC_ATOF_LD
    dw.z0 = dw.z1 = dw.z2 = 0;
    dw.sticky = 0;
    dw.bexp = 0;
    dw_exp = 0;
#endif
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
            if (dot) {
                exp10--;
#ifdef FILC_ATOF_LD
                dw_exp--;
#endif
            }
            continue;
        }
#ifdef FILC_ATOF_LD
        if (ldout) {
            if (filc_atof_wdig(&dw, d)) {
                nd++;
                if (dot)
                    dw_exp--;
            } else {
                if (d)
                    dw.sticky = 1;
                if (!dot)
                    dw_exp++;
            }
        } else
#endif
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
    if (!saw) {
        filc_atof_end(ep, start);
        return filc_atof_bits_ret(fout, ldout, 0, 0, 0, 0);
    }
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
#ifdef FILC_ATOF_LD
            if (ldout)
                filc_atof_addexp(&dw_exp, ev, es);
            else
#endif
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
    if (!nz) {
        filc_atof_end(ep, p);
        return filc_atof_bits_ret(fout, ldout,
            neg ? 0x8000000000000000ULL : 0,
            neg ? 0x80000000u : 0,
            0,
            neg ? 0x8000u : 0);
    }
    filc_atof_end(ep, p);
#ifdef FILC_ATOF_LD
    if (ldout) {
        unsigned long long lm;
        unsigned le;
        int inexact = 0;
        long double y;

        filc_atof_wscale(&dw, dw_exp, neg, &lm, &le, &inexact);
        filc_atof_ld_put(&y, lm, le);
        return filc_atof_ld_ret(fout, ldout, y, 1, inexact);
    }
#endif
    x = filc_atof_u2ld(sig);
    if (exp10 > 0)
        x *= filc_atof_p10(exp10);
    else if (exp10 < 0)
        x /= filc_atof_p10(-exp10);
    return filc_atof_ld_ret(fout, ldout, neg ? -x : x, 1, 1);
}

#ifdef FILC_LIBC_atof
double atof(const char *s)
{
    return filc_atof_conv(s, 0, 0, 0);
}
#endif

#ifdef FILC_LIBC_strtod
double strtod(const char *nptr, char **end)
{
    const char *e = nptr;
    double v;

    v = filc_atof_conv(nptr, &e, 0, 0);
    if (end)
        *end = (char *)e;
    return v;
}
#endif

#ifdef FILC_LIBC_strtof
float strtof(const char *nptr, char **end)
{
    const char *e = nptr;
    float v = 0;

    (void)filc_atof_conv(nptr, &e, &v, 0);
    if (end)
        *end = (char *)e;
    return v;
}
#endif

#ifdef FILC_LIBC_strtold
long double strtold(const char *nptr, char **end)
{
    const char *e = nptr;
    long double v = 0;

    (void)filc_atof_conv(nptr, &e, 0, &v);
    if (end)
        *end = (char *)e;
    return v;
}
#endif

/* C locale only. The locale pointer is not read, so a null locale and
 * the global-locale sentinel both convert like the plain function. */
#ifdef FILC_LIBC_strtod_l
double strtod_l(const char *nptr, char **end, void *loc)
{
    const char *e = nptr;
    double v;

    (void)loc;
    v = filc_atof_conv(nptr, &e, 0, 0);
    if (end)
        *end = (char *)e;
    return v;
}
#endif

#ifdef FILC_LIBC_strtof_l
float strtof_l(const char *nptr, char **end, void *loc)
{
    const char *e = nptr;
    float v = 0;

    (void)loc;
    (void)filc_atof_conv(nptr, &e, &v, 0);
    if (end)
        *end = (char *)e;
    return v;
}
#endif

#ifdef FILC_LIBC_strtold_l
long double strtold_l(const char *nptr, char **end, void *loc)
{
    const char *e = nptr;
    long double v = 0;

    (void)loc;
    (void)filc_atof_conv(nptr, &e, 0, &v);
    if (end)
        *end = (char *)e;
    return v;
}
#endif

#ifdef FILC_LIBC_c99
/* C locale: one byte per wchar, and a byte above 127 does not convert.
 * The end pointer stays inside the wide subject. */
static void filc_wc_narrow(const int *s, char *buf, unsigned cap, unsigned *n)
{
    unsigned i = 0;

    (void)*s;
    while (s[i] && i + 1 < cap) {
        if ((unsigned)s[i] > 127)
            break;
        buf[i] = (char)s[i];
        i++;
    }
    buf[i] = 0;
    *n = i;
}

/* The locale pointer is not read. Conversion matches the plain function. */
static double filc_wcstod(const int *s, int **end)
{
    char buf[256];
    const char *e = 0;
    unsigned n = 0;
    double v;

    filc_wc_narrow(s, buf, 256, &n);
    v = filc_atof_conv(buf, &e, 0, 0);
    if (end)
        *end = (int *)s + (e - buf);
    return v;
}

static float filc_wcstof(const int *s, int **end)
{
    char buf[256];
    const char *e = 0;
    unsigned n = 0;
    float v = 0;

    filc_wc_narrow(s, buf, 256, &n);
    (void)filc_atof_conv(buf, &e, &v, 0);
    if (end)
        *end = (int *)s + (e - buf);
    return v;
}

static long double filc_wcstold(const int *s, int **end)
{
    char buf[256];
    const char *e = 0;
    unsigned n = 0;
    long double v = 0;

    filc_wc_narrow(s, buf, 256, &n);
    (void)filc_atof_conv(buf, &e, 0, &v);
    if (end)
        *end = (int *)s + (e - buf);
    return v;
}

double wcstod(const int *s, int **end)
{
    return filc_wcstod(s, end);
}

float wcstof(const int *s, int **end)
{
    return filc_wcstof(s, end);
}

long double wcstold(const int *s, int **end)
{
    return filc_wcstold(s, end);
}

double wcstod_l(const int *s, int **end, void *loc)
{
    (void)loc;
    return filc_wcstod(s, end);
}

float wcstof_l(const int *s, int **end, void *loc)
{
    (void)loc;
    return filc_wcstof(s, end);
}

long double wcstold_l(const int *s, int **end, void *loc)
{
    (void)loc;
    return filc_wcstold(s, end);
}
#endif
#endif

#ifdef FILC_LIBC_stdio
#include <stdarg.h>

extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);
extern int *__errno_location(void);
extern void *filc_malloc(unsigned long n);
extern void *filc_realloc(void *lower, void *ptr, unsigned long n);
extern void filc_free(void *lower, void *ptr);
extern int filc_io_lock(int *owner, int *depth, int block);
extern void filc_io_unlock(int *owner, int *depth);

/* One member owns every FILE. Calls stay on static helpers so the
 * public names are not intercepted while this file is compiled. */
enum {
    FILC_FF_READ = 1,
    FILC_FF_WRITE = 2,
    FILC_FF_EOF = 4,
    FILC_FF_ERR = 8,
    FILC_FF_UNGOT = 16,
    FILC_FF_STATIC = 32
};

struct FilcFile {
    int fd;
    int flags;
    int ungot;
    int lock_owner;
    int lock_depth;
};

typedef struct FilcFile FILE;

static struct FilcFile filc_stdin_obj = { 0, FILC_FF_READ | FILC_FF_STATIC, 0 };
static struct FilcFile filc_stdout_obj = { 1, FILC_FF_WRITE | FILC_FF_STATIC, 0 };
static struct FilcFile filc_stderr_obj = { 2, FILC_FF_WRITE | FILC_FF_STATIC, 0 };

FILE *stdin = &filc_stdin_obj;
FILE *stdout = &filc_stdout_obj;
FILE *stderr = &filc_stderr_obj;

static void filc_io_cstr(const char *s)
{
    while (*s)
        s++;
}

static int filc_io_space(int c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\v' || c == '\f'
        || c == '\r';
}

static int filc_io_get(struct FilcFile *f)
{
    unsigned char c;
    long r;

    if (f->flags & FILC_FF_UNGOT) {
        f->flags &= ~FILC_FF_UNGOT;
        return f->ungot & 255;
    }
    if (!(f->flags & FILC_FF_READ)) {
        f->flags |= FILC_FF_ERR;
        *__errno_location() = 9;
        return -1;
    }
    r = filc_syscall(0, f->fd, (long)&c, 1, 0, 0, 0);
    if (r < 0) {
        f->flags |= FILC_FF_ERR;
        *__errno_location() = (int)-r;
        return -1;
    }
    if (r == 0) {
        f->flags |= FILC_FF_EOF;
        return -1;
    }
    return c;
}

static void filc_io_unget(struct FilcFile *f, int c)
{
    if (c < 0)
        return;
    f->ungot = c;
    f->flags |= FILC_FF_UNGOT;
    f->flags &= ~FILC_FF_EOF;
}

static int filc_io_put(struct FilcFile *f, char c)
{
    long r;

    if (!(f->flags & FILC_FF_WRITE)) {
        f->flags |= FILC_FF_ERR;
        *__errno_location() = 9;
        return -1;
    }
    r = filc_syscall(1, f->fd, (long)&c, 1, 0, 0, 0);
    if (r < 0) {
        f->flags |= FILC_FF_ERR;
        *__errno_location() = (int)-r;
        return -1;
    }
    if (r == 0) {
        f->flags |= FILC_FF_ERR;
        return -1;
    }
    return 0;
}

static long filc_io_seek(struct FilcFile *f, long off, int whence)
{
    long r;

    f->flags &= ~FILC_FF_UNGOT;
    r = filc_syscall(8, f->fd, off, whence, 0, 0, 0);
    if (r < 0) {
        *__errno_location() = (int)-r;
        return -1;
    }
    f->flags &= ~FILC_FF_EOF;
    return r;
}

static long filc_io_tell(struct FilcFile *f)
{
    long r = filc_syscall(8, f->fd, 0, 1, 0, 0, 0);

    if (r < 0) {
        *__errno_location() = (int)-r;
        return -1;
    }
    if ((f->flags & FILC_FF_UNGOT) && r > 0)
        r--;
    return r;
}

static int filc_io_eof(struct FilcFile *f)
{
    return (f->flags & FILC_FF_EOF) ? 1 : 0;
}

static int filc_io_error(struct FilcFile *f)
{
    return (f->flags & FILC_FF_ERR) ? 1 : 0;
}

static void filc_io_clearerr(struct FilcFile *f)
{
    f->flags &= ~(FILC_FF_EOF | FILC_FF_ERR);
}

static int filc_io_flush(struct FilcFile *f)
{
    if (!f)
        return 0;
    (void)f->fd;
    return 0;
}

static int filc_io_fileno(struct FilcFile *f)
{
    return f->fd;
}

static int filc_io_putc(struct FilcFile *f, int c)
{
    if (filc_io_put(f, (char)c) < 0)
        return -1;
    return (unsigned char)c;
}

struct FilcOut {
    struct FilcFile *fp;
    char *buf;
    unsigned long n;
    unsigned long count;
    int err;
    int heap;
};

static void filc_out_ch(struct FilcOut *o, char c)
{
    unsigned long need, nn;
    char *p;

    if (o->err)
        return;
    if (o->fp) {
        if (filc_io_put(o->fp, c) < 0)
            o->err = 1;
        else
            o->count++;
        return;
    }
    if (o->heap) {
        need = o->count + 2;
        if (o->n < need) {
            nn = o->n ? o->n * 2 : 16;
            if (nn < need)
                nn = need;
            if (o->buf)
                p = filc_realloc(o->buf, o->buf, nn);
            else
                p = filc_malloc(nn);
            if (!p) {
                o->err = 1;
                *__errno_location() = 12;
                return;
            }
            o->buf = p;
            o->n = nn;
        }
        o->buf[o->count++] = c;
        return;
    }
    if (o->buf && o->n > 0 && o->count < o->n - 1)
        o->buf[o->count] = c;
    o->count++;
}

static void filc_out_done(struct FilcOut *o)
{
    if (o->heap) {
        if (!o->buf) {
            o->buf = filc_malloc(1);
            if (!o->buf) {
                o->err = 1;
                *__errno_location() = 12;
                return;
            }
            o->n = 1;
        }
        o->buf[o->count] = 0;
        return;
    }
    if (o->fp || !o->buf || o->n == 0)
        return;
    if (o->count < o->n)
        o->buf[o->count] = 0;
    else
        o->buf[o->n - 1] = 0;
}

static void filc_out_u(struct FilcOut *o, unsigned v)
{
    char tmp[16];
    int i = 0;

    if (v == 0) {
        filc_out_ch(o, '0');
        return;
    }
    while (v) {
        tmp[i++] = (char)('0' + (v % 10));
        v /= 10;
    }
    while (i)
        filc_out_ch(o, tmp[--i]);
}

static void filc_out_d(struct FilcOut *o, int v)
{
    unsigned u;

    if (v < 0) {
        filc_out_ch(o, '-');
        u = (unsigned)(-(v + 1)) + 1;
    } else {
        u = (unsigned)v;
    }
    filc_out_u(o, u);
}

static void filc_out_s(struct FilcOut *o, const char *s)
{
    while (*s)
        filc_out_ch(o, *s++);
}

/* Precision stops at the count. Each examined byte is a checked read,
 * so a precision past the object aborts even when the bytes are not NUL. */
static void filc_out_sn(struct FilcOut *o, const char *s, int prec)
{
    int i;

    if (prec < 0) {
        filc_out_s(o, s);
        return;
    }
    for (i = 0; i < prec && s[i]; i++)
        filc_out_ch(o, s[i]);
}

struct FilcConv {
    char conv;
    int arg;
    int prec_arg;
    int prec;
    const char *next;
};

enum {
    FILC_FA_GAP = 0,
    FILC_FA_INT = 1,
    FILC_FA_PTR = 2
};

/* p points at the first character after '%'. */
static void filc_parse_conv(const char *p, struct FilcConv *c)
{
    int v;
    const char *q;

    c->arg = 0;
    c->prec_arg = -1;
    c->prec = -1;
    c->conv = 0;
    if (*p >= '1' && *p <= '9') {
        q = p;
        v = 0;
        while (*q >= '0' && *q <= '9')
            v = v * 10 + (*q++ - '0');
        if (*q == '$') {
            c->arg = v;
            p = q + 1;
        }
    }
    if (*p == '.') {
        p++;
        if (*p == '*') {
            p++;
            c->prec_arg = 0;
            c->prec = -2;
            if (*p >= '1' && *p <= '9') {
                q = p;
                v = 0;
                while (*q >= '0' && *q <= '9')
                    v = v * 10 + (*q++ - '0');
                if (*q == '$') {
                    c->prec_arg = v;
                    p = q + 1;
                }
            }
        } else {
            v = 0;
            while (*p >= '0' && *p <= '9')
                v = v * 10 + (*p++ - '0');
            c->prec = v;
        }
    }
    c->conv = *p;
    c->next = *p ? p + 1 : p;
}

/* Record the type of each positional argument the format names.
 * A gap stays FILC_FA_GAP and is skipped as one pointer-sized slot,
 * which matches int and pointer arguments on this ABI. */
static int filc_fmt_types(const char *fmt, unsigned char *ty, int max)
{
    int maxn = 0;
    int seq = 0;
    struct FilcConv c;

    while (*fmt) {
        int idx;
        if (*fmt != '%') {
            fmt++;
            continue;
        }
        fmt++;
        if (*fmt == 0 || *fmt == '%') {
            if (*fmt)
                fmt++;
            continue;
        }
        filc_parse_conv(fmt, &c);
        if (c.prec_arg >= 0) {
            idx = c.prec_arg ? c.prec_arg : ++seq;
            if (idx >= 1 && idx <= max)
                ty[idx] = FILC_FA_INT;
            if (idx > maxn)
                maxn = idx;
        }
        idx = c.arg ? c.arg : ++seq;
        if (c.conv == 's' || c.conv == 'd') {
            if (idx >= 1 && idx <= max)
                ty[idx] = (c.conv == 's') ? FILC_FA_PTR : FILC_FA_INT;
            if (idx > maxn)
                maxn = idx;
        }
        fmt = c.next;
    }
    return maxn;
}

extern void *filc_va_peek(void *lower, void *ap);
extern int filc_cap_contains(void *cap, unsigned long val);

/* A positional format may omit an earlier argument. An integer gap
 * must not consume a pointer capability; a pointer gap must. The
 * next capability matches the gap only when that argument is the
 * pointer the capability names. */
static int filc_gap_is_ptr(va_list ap, int idx)
{
    unsigned gp0;
    char *save;
    unsigned long val;
    unsigned off;

    (void)idx;
    gp0 = ap->gp_offset;
    save = ap->reg_save_area;
    if (!save)
        return 0;
    off = gp0;
    if (off + 8u > 48u)
        return 0;
    val = *(unsigned long *)(save + off);
    return filc_cap_contains(filc_va_peek(ap, ap), val);
}

static int filc_fmt_has_pos(const char *fmt)
{
    while (*fmt) {
        const char *q;
        if (*fmt != '%') {
            fmt++;
            continue;
        }
        fmt++;
        q = fmt;
        while (*q && *q != '%' && *q != 's' && *q != 'd') {
            if (*q == '$')
                return 1;
            q++;
        }
        fmt = q;
    }
    return 0;
}

/* va_arg stays in the variadic function. A helper would take the wrong caps. */
#define FILC_RUN_FORMAT(FP, BUF, N, RET) \
    do { \
        struct FilcOut filc_o; \
        va_list filc_ap; \
        const char *filc_fmt = fmt; \
        unsigned char filc_ty[33]; \
        void *filc_pv[33]; \
        int filc_iv[33]; \
        int filc_i; \
        int filc_maxn; \
        int filc_posmode; \
        filc_o.fp = (FP); \
        filc_o.buf = (BUF); \
        filc_o.n = (N); \
        filc_o.count = 0; \
        filc_o.err = 0; \
        filc_o.heap = 0; \
        for (filc_i = 0; filc_i < 33; filc_i++) { \
            filc_ty[filc_i] = 0; \
            filc_pv[filc_i] = 0; \
            filc_iv[filc_i] = 0; \
        } \
        filc_maxn = filc_fmt_types(fmt, filc_ty, 32); \
        filc_posmode = filc_fmt_has_pos(fmt); \
        va_start(filc_ap, fmt); \
        if (filc_posmode) { \
            for (filc_i = 1; filc_i <= filc_maxn; filc_i++) { \
                if (filc_ty[filc_i] == FILC_FA_INT) \
                    filc_iv[filc_i] = va_arg(filc_ap, int); \
                else if (filc_ty[filc_i] == FILC_FA_PTR) \
                    filc_pv[filc_i] = va_arg(filc_ap, void *); \
                else if (filc_gap_is_ptr(filc_ap, filc_i)) \
                    filc_pv[filc_i] = va_arg(filc_ap, void *); \
                else \
                    (void)va_arg(filc_ap, unsigned long); \
            } \
        } \
        while (*filc_fmt && !filc_o.err) { \
            struct FilcConv filc_c; \
            if (*filc_fmt != '%') { \
                filc_out_ch(&filc_o, *filc_fmt++); \
                continue; \
            } \
            filc_fmt++; \
            if (*filc_fmt == 0) \
                break; \
            if (*filc_fmt == '%') { \
                filc_out_ch(&filc_o, '%'); \
                filc_fmt++; \
                continue; \
            } \
            filc_parse_conv(filc_fmt, &filc_c); \
            if (filc_c.conv == 'd' || filc_c.conv == 's') { \
                int filc_prec = filc_c.prec; \
                if (filc_c.prec_arg >= 0) { \
                    if (filc_posmode) \
                        filc_prec = filc_iv[filc_c.prec_arg ? filc_c.prec_arg : 0]; \
                    else \
                        filc_prec = va_arg(filc_ap, int); \
                } \
                if (filc_c.conv == 'd') { \
                    int filc_v; \
                    if (filc_posmode) \
                        filc_v = filc_iv[filc_c.arg]; \
                    else \
                        filc_v = va_arg(filc_ap, int); \
                    filc_out_d(&filc_o, filc_v); \
                } else { \
                    const char *filc_s; \
                    if (filc_posmode) \
                        filc_s = (const char *)filc_pv[filc_c.arg]; \
                    else \
                        filc_s = va_arg(filc_ap, const char *); \
                    filc_out_sn(&filc_o, filc_s, filc_prec); \
                } \
                filc_fmt = filc_c.next; \
            } else { \
                filc_out_ch(&filc_o, *filc_fmt++); \
            } \
        } \
        va_end(filc_ap); \
        if (filc_o.err) \
            (RET) = -1; \
        else { \
            filc_out_done(&filc_o); \
            (RET) = (int)filc_o.count; \
        } \
    } while (0)

struct FilcIn {
    struct FilcFile *fp;
    const char *s;
    int nread;
    int eof;
};

static int filc_in_get(struct FilcIn *in)
{
    int c;

    if (in->fp) {
        c = filc_io_get(in->fp);
    } else if (!in->s || !*in->s) {
        c = -1;
    } else {
        c = (unsigned char)*in->s++;
    }
    if (c < 0) {
        in->eof = 1;
        return -1;
    }
    in->nread++;
    return c;
}

static void filc_in_unget(struct FilcIn *in, int c)
{
    if (c < 0)
        return;
    in->nread--;
    if (in->fp)
        filc_io_unget(in->fp, c);
    else
        in->s--;
}

static int filc_scan_d(struct FilcIn *in, int *out)
{
    int c, any = 0, sign = 1;
    unsigned u = 0;

    c = filc_in_get(in);
    while (filc_io_space(c))
        c = filc_in_get(in);
    if (c == '+' || c == '-') {
        if (c == '-')
            sign = -1;
        c = filc_in_get(in);
    }
    while (c >= '0' && c <= '9') {
        any = 1;
        u = u * 10u + (unsigned)(c - '0');
        c = filc_in_get(in);
    }
    filc_in_unget(in, c);
    if (!any)
        return 0;
    if (sign < 0)
        *out = (int)(0u - u);
    else
        *out = (int)u;
    return 1;
}

static int filc_hex(int c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

static int filc_scan_p(struct FilcIn *in, void **out)
{
    int c, d, any = 0;
    unsigned long v = 0;

    c = filc_in_get(in);
    while (filc_io_space(c))
        c = filc_in_get(in);
    if (c == '0') {
        int n = filc_in_get(in);
        if (n == 'x' || n == 'X')
            c = filc_in_get(in);
        else {
            any = 1;
            filc_in_unget(in, n);
            c = '0';
        }
    }
    while ((d = filc_hex(c)) >= 0) {
        any = 1;
        v = (v << 4) | (unsigned)d;
        c = filc_in_get(in);
    }
    filc_in_unget(in, c);
    if (!any)
        return 0;
    *out = (void *)v;
    return 1;
}

static int filc_scan_fail(struct FilcIn *in, int assigned)
{
    if (assigned == 0 && in->eof) {
        if (!in->fp)
            *__errno_location() = 0;
        return -1;
    }
    return assigned;
}

#define FILC_RUN_SCAN(FP, S, RET) \
    do { \
        struct FilcIn filc_in; \
        va_list filc_ap; \
        const char *filc_fmt = fmt; \
        int filc_as = 0; \
        int filc_stop = 0; \
        filc_in.fp = (FP); \
        filc_in.s = (S); \
        filc_in.nread = 0; \
        filc_in.eof = 0; \
        va_start(filc_ap, fmt); \
        while (*filc_fmt && !filc_stop) { \
            if (*filc_fmt == '%') { \
                filc_fmt++; \
                if (*filc_fmt == 0) \
                    filc_stop = 1; \
                else if (*filc_fmt == '%') { \
                    int c = filc_in_get(&filc_in); \
                    if (c != '%') { \
                        filc_in_unget(&filc_in, c); \
                        filc_as = filc_scan_fail(&filc_in, filc_as); \
                        filc_stop = 1; \
                    } else \
                        filc_fmt++; \
                } else if (*filc_fmt == 'd') { \
                    if (!filc_scan_d(&filc_in, va_arg(filc_ap, int *))) { \
                        filc_as = filc_scan_fail(&filc_in, filc_as); \
                        filc_stop = 1; \
                    } else { \
                        filc_as++; \
                        filc_fmt++; \
                    } \
                } else if (*filc_fmt == 'n') { \
                    *va_arg(filc_ap, int *) = filc_in.nread; \
                    filc_fmt++; \
                } else if (*filc_fmt == 'p') { \
                    if (!filc_scan_p(&filc_in, va_arg(filc_ap, void **))) { \
                        filc_as = filc_scan_fail(&filc_in, filc_as); \
                        filc_stop = 1; \
                    } else { \
                        filc_as++; \
                        filc_fmt++; \
                    } \
                } else \
                    filc_stop = 1; \
            } else if (filc_io_space((unsigned char)*filc_fmt)) { \
                int c = filc_in_get(&filc_in); \
                while (filc_io_space(c)) \
                    c = filc_in_get(&filc_in); \
                filc_in_unget(&filc_in, c); \
                while (filc_io_space((unsigned char)*filc_fmt)) \
                    filc_fmt++; \
            } else { \
                int c = filc_in_get(&filc_in); \
                if (c != (unsigned char)*filc_fmt) { \
                    filc_in_unget(&filc_in, c); \
                    filc_as = filc_scan_fail(&filc_in, filc_as); \
                    filc_stop = 1; \
                } else \
                    filc_fmt++; \
            } \
        } \
        va_end(filc_ap); \
        (RET) = filc_as; \
    } while (0)

static int filc_io_mode(const char *mode, int *rd, int *wr, int *creat,
    int *trunc, int *app)
{
    int i;

    filc_io_cstr(mode);
    if (mode[0] != 'r' && mode[0] != 'w' && mode[0] != 'a') {
        *__errno_location() = 22;
        return -1;
    }
    *rd = mode[0] == 'r';
    *wr = mode[0] != 'r';
    *creat = mode[0] != 'r';
    *trunc = mode[0] == 'w';
    *app = mode[0] == 'a';
    for (i = 1; mode[i]; i++) {
        if (mode[i] == '+')
            *rd = *wr = 1;
        else if (mode[i] != 'b') {
            *__errno_location() = 22;
            return -1;
        }
    }
    return 0;
}

static FILE *filc_io_open(const char *path, const char *mode)
{
    int rd, wr, creat, trunc, app, acc, ofl, fd;
    struct FilcFile *fp;

    filc_io_cstr(path);
    if (filc_io_mode(mode, &rd, &wr, &creat, &trunc, &app) < 0)
        return 0;
    if (rd && wr)
        acc = 2;
    else if (wr)
        acc = 1;
    else
        acc = 0;
    ofl = acc;
    if (creat)
        ofl |= 64;
    if (trunc)
        ofl |= 512;
    if (app)
        ofl |= 1024;
    fd = (int)filc_syscall(2, (long)path, ofl, 0644, 0, 0, 0);
    if (fd < 0) {
        *__errno_location() = -fd;
        return 0;
    }
    fp = filc_malloc(sizeof *fp);
    if (!fp) {
        filc_syscall(3, fd, 0, 0, 0, 0, 0);
        *__errno_location() = 12;
        return 0;
    }
    fp->fd = fd;
    fp->flags = (rd ? FILC_FF_READ : 0) | (wr ? FILC_FF_WRITE : 0);
    fp->ungot = 0;
    fp->lock_owner = 0;
    fp->lock_depth = 0;
    return fp;
}

static FILE *filc_io_fdopen(int fd, const char *mode)
{
    int rd, wr, creat, trunc, app;
    struct FilcFile *fp;

    if (fd < 0) {
        *__errno_location() = 9;
        return 0;
    }
    if (filc_io_mode(mode, &rd, &wr, &creat, &trunc, &app) < 0)
        return 0;
    fp = filc_malloc(sizeof *fp);
    if (!fp) {
        *__errno_location() = 12;
        return 0;
    }
    fp->fd = fd;
    fp->flags = (rd ? FILC_FF_READ : 0) | (wr ? FILC_FF_WRITE : 0);
    fp->ungot = 0;
    fp->lock_owner = 0;
    fp->lock_depth = 0;
    return fp;
}

FILE *fopen(const char *path, const char *mode)
{
    return filc_io_open(path, mode);
}

FILE *fopen64(const char *path, const char *mode)
{
    return filc_io_open(path, mode);
}

FILE *fdopen(int fd, const char *mode)
{
    return filc_io_fdopen(fd, mode);
}

static int filc_io_fclose(struct FilcFile *f)
{
    int st = f->flags & FILC_FF_STATIC;
    int r;

    if (f->fd >= 0) {
        r = (int)filc_syscall(3, f->fd, 0, 0, 0, 0, 0);
        if (r < 0) {
            *__errno_location() = -r;
            return -1;
        }
    }
    if (st) {
        f->fd = -1;
        f->flags = FILC_FF_STATIC;
        return 0;
    }
    filc_free(f, f);
    return 0;
}

int fclose(FILE *fp)
{
    return filc_io_fclose(fp);
}

extern char **filc_env_block(void);

static struct {
    int fd;
    long pid;
} filc_popen_tab[8];

static int filc_popen_save(int fd, long pid)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (filc_popen_tab[i].pid == 0) {
            filc_popen_tab[i].fd = fd;
            filc_popen_tab[i].pid = pid;
            return 0;
        }
    }
    return -1;
}

static long filc_popen_take(int fd)
{
    int i;

    for (i = 0; i < 8; i++) {
        if (filc_popen_tab[i].pid && filc_popen_tab[i].fd == fd) {
            long pid = filc_popen_tab[i].pid;

            filc_popen_tab[i].pid = 0;
            filc_popen_tab[i].fd = 0;
            return pid;
        }
    }
    return -1;
}

static int filc_popen_wait(long pid)
{
    long wr;
    int st;

    for (;;) {
        wr = filc_syscall(61, pid, (long)&st, 0, 0, 0, 0);
        if (wr >= 0)
            return st;
        if (wr != -4) {
            *__errno_location() = (int)-wr;
            return -1;
        }
    }
}

static void filc_popen_child(int read_end, int write_end, int to_fd,
    char **argv, char **env)
{
    int from = to_fd == 1 ? write_end : read_end;

    if (from != to_fd)
        filc_syscall(33, from, to_fd, 0, 0, 0, 0);
    if (read_end != to_fd)
        filc_syscall(3, read_end, 0, 0, 0, 0, 0);
    if (write_end != to_fd)
        filc_syscall(3, write_end, 0, 0, 0, 0, 0);
    filc_syscall(59, (long)"/bin/sh", (long)argv, (long)env, 0, 0, 0);
    filc_syscall(231, 127, 0, 0, 0, 0, 0);
}

FILE *popen(const char *cmd, const char *mode)
{
    int pfd[2];
    int rd, wr, creat, trunc, app;
    long r;
    long pid;
    char *argv[4];
    char *empty[1];
    char **env;
    int parent_fd;
    int to_fd;
    FILE *fp;

    filc_io_cstr(cmd);
    filc_io_cstr(mode);
    if (filc_io_mode(mode, &rd, &wr, &creat, &trunc, &app) < 0)
        return 0;
    pfd[0] = -1;
    pfd[1] = -1;
    r = filc_syscall(22, (long)pfd, 0, 0, 0, 0, 0);
    if (r < 0) {
        *__errno_location() = (int)-r;
        return 0;
    }
    argv[0] = (char *)"/bin/sh";
    argv[1] = (char *)"-c";
    argv[2] = (char *)cmd;
    argv[3] = 0;
    env = filc_env_block();
    if (!env) {
        empty[0] = 0;
        env = empty;
    }
    pid = filc_syscall(57, 0, 0, 0, 0, 0, 0);
    if (pid < 0) {
        filc_syscall(3, pfd[0], 0, 0, 0, 0, 0);
        filc_syscall(3, pfd[1], 0, 0, 0, 0, 0);
        *__errno_location() = (int)-pid;
        return 0;
    }
    to_fd = mode[0] == 'r' ? 1 : 0;
    if (pid == 0)
        filc_popen_child(pfd[0], pfd[1], to_fd, argv, env);
    if (to_fd == 1) {
        filc_syscall(3, pfd[1], 0, 0, 0, 0, 0);
        parent_fd = pfd[0];
    } else {
        filc_syscall(3, pfd[0], 0, 0, 0, 0, 0);
        parent_fd = pfd[1];
    }
    if (filc_popen_save(parent_fd, pid) < 0) {
        filc_syscall(3, parent_fd, 0, 0, 0, 0, 0);
        filc_popen_wait(pid);
        *__errno_location() = 12;
        return 0;
    }
    fp = filc_io_fdopen(parent_fd, mode);
    if (!fp) {
        filc_popen_take(parent_fd);
        filc_syscall(3, parent_fd, 0, 0, 0, 0, 0);
        filc_popen_wait(pid);
        return 0;
    }
    return fp;
}

int pclose(FILE *fp)
{
    struct FilcFile *f = fp;
    int fd = f->fd;
    long pid = filc_popen_take(fd);
    int cr;
    int st;

    cr = filc_io_fclose(f);
    if (pid < 0) {
        *__errno_location() = 10;
        return -1;
    }
    st = filc_popen_wait(pid);
    if (cr != 0)
        return -1;
    return st;
}

int fflush(FILE *fp)
{
    return filc_io_flush(fp);
}

int fflush_unlocked(FILE *fp)
{
    return filc_io_flush(fp);
}

static unsigned long filc_io_read(void *ptr, unsigned long size,
    unsigned long nmemb, struct FilcFile *f)
{
    unsigned char *b = ptr;
    unsigned long total, got = 0, i;
    unsigned char sink;

    (void)f->fd;
    if (size == 0 || nmemb == 0)
        return 0;
    total = size * nmemb;
    for (i = 0; i < total; i++) {
        sink = b[i];
        b[i] = sink;
    }
    if (!(f->flags & FILC_FF_READ)) {
        f->flags |= FILC_FF_ERR;
        *__errno_location() = 9;
        return 0;
    }
    if (f->flags & FILC_FF_UNGOT) {
        b[0] = (unsigned char)f->ungot;
        f->flags &= ~FILC_FF_UNGOT;
        got = 1;
    }
    while (got < total) {
        long r = filc_syscall(0, f->fd, (long)(b + got), (long)(total - got),
            0, 0, 0);
        if (r < 0) {
            f->flags |= FILC_FF_ERR;
            *__errno_location() = (int)-r;
            break;
        }
        if (r == 0) {
            f->flags |= FILC_FF_EOF;
            break;
        }
        got += (unsigned long)r;
    }
    return got / size;
}

static unsigned long filc_io_bwrite(const void *ptr, unsigned long size,
    unsigned long nmemb, struct FilcFile *f)
{
    const unsigned char *b = ptr;
    unsigned long total, put = 0, i;
    unsigned char sink;

    (void)f->fd;
    if (size == 0 || nmemb == 0)
        return 0;
    total = size * nmemb;
    sink = 0;
    for (i = 0; i < total; i++)
        sink |= b[i];
    (void)sink;
    if (!(f->flags & FILC_FF_WRITE)) {
        f->flags |= FILC_FF_ERR;
        *__errno_location() = 9;
        return 0;
    }
    f->flags &= ~FILC_FF_UNGOT;
    while (put < total) {
        long r = filc_syscall(1, f->fd, (long)(b + put), (long)(total - put),
            0, 0, 0);
        if (r < 0) {
            f->flags |= FILC_FF_ERR;
            *__errno_location() = (int)-r;
            break;
        }
        if (r == 0) {
            f->flags |= FILC_FF_ERR;
            break;
        }
        put += (unsigned long)r;
    }
    return put / size;
}

unsigned long fread(void *ptr, unsigned long size, unsigned long nmemb, FILE *fp)
{
    return filc_io_read(ptr, size, nmemb, fp);
}

unsigned long fread_unlocked(void *ptr, unsigned long size, unsigned long nmemb,
    FILE *fp)
{
    return filc_io_read(ptr, size, nmemb, fp);
}

unsigned long fwrite(const void *ptr, unsigned long size, unsigned long nmemb,
    FILE *fp)
{
    return filc_io_bwrite(ptr, size, nmemb, fp);
}

unsigned long fwrite_unlocked(const void *ptr, unsigned long size,
    unsigned long nmemb, FILE *fp)
{
    return filc_io_bwrite(ptr, size, nmemb, fp);
}

int fgetc(FILE *fp)
{
    return filc_io_get(fp);
}

int getc(FILE *fp)
{
    return filc_io_get(fp);
}

int fgetc_unlocked(FILE *fp)
{
    return filc_io_get(fp);
}

int getc_unlocked(FILE *fp)
{
    return filc_io_get(fp);
}

int fseek(FILE *fp, long off, int whence)
{
    if (filc_io_seek(fp, off, whence) < 0)
        return -1;
    return 0;
}

int fseeko(FILE *fp, long off, int whence)
{
    if (filc_io_seek(fp, off, whence) < 0)
        return -1;
    return 0;
}

long ftell(FILE *fp)
{
    return filc_io_tell(fp);
}

long ftello(FILE *fp)
{
    return filc_io_tell(fp);
}

int feof(FILE *fp)
{
    return filc_io_eof(fp);
}

int feof_unlocked(FILE *fp)
{
    return filc_io_eof(fp);
}

int ferror(FILE *fp)
{
    return filc_io_error(fp);
}

int ferror_unlocked(FILE *fp)
{
    return filc_io_error(fp);
}

void clearerr(FILE *fp)
{
    filc_io_clearerr(fp);
}

void clearerr_unlocked(FILE *fp)
{
    filc_io_clearerr(fp);
}

int fileno(FILE *fp)
{
    return filc_io_fileno(fp);
}

int fileno_unlocked(FILE *fp)
{
    return filc_io_fileno(fp);
}

void rewind(FILE *fp)
{
    struct FilcFile *f = fp;

    (void)filc_io_seek(f, 0, 0);
    f->flags &= ~(FILC_FF_EOF | FILC_FF_ERR);
}

int remove(const char *path)
{
    int r;

    filc_io_cstr(path);
    r = (int)filc_syscall(87, (long)path, 0, 0, 0, 0, 0);
    if (r < 0) {
        *__errno_location() = -r;
        return -1;
    }
    return 0;
}

int fprintf(FILE *fp, const char *fmt, ...)
{
    int r;

    (void)fp->fd;
    FILC_RUN_FORMAT(fp, 0, 0, r);
    return r;
}

int sprintf(char *buf, const char *fmt, ...)
{
    int r;

    FILC_RUN_FORMAT(0, buf, ~(unsigned long)0, r);
    return r;
}

int snprintf(char *buf, unsigned long n, const char *fmt, ...)
{
    int r;

    FILC_RUN_FORMAT(0, buf, n, r);
    return r;
}

int fscanf(FILE *fp, const char *fmt, ...)
{
    int r;

    (void)fp->fd;
    FILC_RUN_SCAN(fp, 0, r);
    return r;
}

int __isoc99_fscanf(FILE *fp, const char *fmt, ...)
{
    int r;

    (void)fp->fd;
    FILC_RUN_SCAN(fp, 0, r);
    return r;
}

int sscanf(const char *s, const char *fmt, ...)
{
    int r;

    (void)*s;
    FILC_RUN_SCAN(0, s, r);
    return r;
}

int __isoc99_sscanf(const char *s, const char *fmt, ...)
{
    int r;

    (void)*s;
    FILC_RUN_SCAN(0, s, r);
    return r;
}

#define FILC_VFMT(FP, BUF, N, AP, RET) \
    FILC_VFMT_AT(FP, BUF, N, AP, RET, 0, 0)

#define FILC_VFMT_AT(FP, BUF, N, AP, RET, HEAP, OUTP) \
    do { \
        struct FilcOut filc_o; \
        const char *filc_fmt = fmt; \
        filc_o.fp = (FP); \
        filc_o.buf = (BUF); \
        filc_o.n = (N); \
        filc_o.count = 0; \
        filc_o.err = 0; \
        filc_o.heap = (HEAP); \
        { \
            unsigned char filc_ty[33]; \
            void *filc_pv[33]; \
            int filc_iv[33]; \
            int filc_i; \
            int filc_maxn; \
            int filc_posmode; \
            for (filc_i = 0; filc_i < 33; filc_i++) { \
                filc_ty[filc_i] = 0; \
                filc_pv[filc_i] = 0; \
                filc_iv[filc_i] = 0; \
            } \
            filc_maxn = filc_fmt_types(fmt, filc_ty, 32); \
            filc_posmode = filc_fmt_has_pos(fmt); \
            if (filc_posmode) { \
                for (filc_i = 1; filc_i <= filc_maxn; filc_i++) { \
                    if (filc_ty[filc_i] == FILC_FA_INT) \
                        filc_iv[filc_i] = va_arg(AP, int); \
                    else if (filc_ty[filc_i] == FILC_FA_PTR) \
                        filc_pv[filc_i] = va_arg(AP, void *); \
                    else if (filc_gap_is_ptr(AP, filc_i)) \
                        filc_pv[filc_i] = va_arg(AP, void *); \
                    else \
                        (void)va_arg(AP, unsigned long); \
                } \
            } \
            while (*filc_fmt && !filc_o.err) { \
                struct FilcConv filc_c; \
                if (*filc_fmt != '%') { \
                    filc_out_ch(&filc_o, *filc_fmt++); \
                    continue; \
                } \
                filc_fmt++; \
                if (*filc_fmt == 0) \
                    break; \
                if (*filc_fmt == '%') { \
                    filc_out_ch(&filc_o, '%'); \
                    filc_fmt++; \
                    continue; \
                } \
                filc_parse_conv(filc_fmt, &filc_c); \
                if (filc_c.conv == 'd' || filc_c.conv == 's') { \
                    int filc_prec = filc_c.prec; \
                    if (filc_c.prec_arg >= 0) { \
                        if (filc_posmode) \
                            filc_prec = filc_iv[filc_c.prec_arg ? filc_c.prec_arg : 0]; \
                        else \
                            filc_prec = va_arg(AP, int); \
                    } \
                    if (filc_c.conv == 'd') { \
                        int filc_v; \
                        if (filc_posmode) \
                            filc_v = filc_iv[filc_c.arg]; \
                        else \
                            filc_v = va_arg(AP, int); \
                        filc_out_d(&filc_o, filc_v); \
                    } else { \
                        const char *filc_s; \
                        if (filc_posmode) \
                            filc_s = (const char *)filc_pv[filc_c.arg]; \
                        else \
                            filc_s = va_arg(AP, const char *); \
                        filc_out_sn(&filc_o, filc_s, filc_prec); \
                    } \
                    filc_fmt = filc_c.next; \
                } else { \
                    filc_out_ch(&filc_o, *filc_fmt++); \
                } \
            } \
        } \
        if (!filc_o.err) \
            filc_out_done(&filc_o); \
        if (filc_o.err) { \
            if (filc_o.heap && filc_o.buf) \
                filc_free(filc_o.buf, filc_o.buf); \
            (RET) = -1; \
        } else { \
            if ((OUTP) != 0) \
                *(char **)(OUTP) = filc_o.buf; \
            (RET) = (int)filc_o.count; \
        } \
    } while (0)

#define FILC_VSCAN(FP, S, AP, RET) \
    do { \
        struct FilcIn filc_in; \
        const char *filc_fmt = fmt; \
        int filc_as = 0; \
        int filc_stop = 0; \
        filc_in.fp = (FP); \
        filc_in.s = (S); \
        filc_in.nread = 0; \
        filc_in.eof = 0; \
        while (*filc_fmt && !filc_stop) { \
            if (*filc_fmt == '%') { \
                filc_fmt++; \
                if (*filc_fmt == 0) \
                    filc_stop = 1; \
                else if (*filc_fmt == '%') { \
                    int c = filc_in_get(&filc_in); \
                    if (c != '%') { \
                        filc_in_unget(&filc_in, c); \
                        filc_as = filc_scan_fail(&filc_in, filc_as); \
                        filc_stop = 1; \
                    } else \
                        filc_fmt++; \
                } else if (*filc_fmt == 'd') { \
                    if (!filc_scan_d(&filc_in, va_arg(AP, int *))) { \
                        filc_as = filc_scan_fail(&filc_in, filc_as); \
                        filc_stop = 1; \
                    } else { \
                        filc_as++; \
                        filc_fmt++; \
                    } \
                } else if (*filc_fmt == 'n') { \
                    *va_arg(AP, int *) = filc_in.nread; \
                    filc_fmt++; \
                } else if (*filc_fmt == 'p') { \
                    if (!filc_scan_p(&filc_in, va_arg(AP, void **))) { \
                        filc_as = filc_scan_fail(&filc_in, filc_as); \
                        filc_stop = 1; \
                    } else { \
                        filc_as++; \
                        filc_fmt++; \
                    } \
                } else \
                    filc_stop = 1; \
            } else if (filc_io_space((unsigned char)*filc_fmt)) { \
                int c = filc_in_get(&filc_in); \
                while (filc_io_space(c)) \
                    c = filc_in_get(&filc_in); \
                filc_in_unget(&filc_in, c); \
                while (filc_io_space((unsigned char)*filc_fmt)) \
                    filc_fmt++; \
            } else { \
                int c = filc_in_get(&filc_in); \
                if (c != (unsigned char)*filc_fmt) { \
                    filc_in_unget(&filc_in, c); \
                    filc_as = filc_scan_fail(&filc_in, filc_as); \
                    filc_stop = 1; \
                } else \
                    filc_fmt++; \
            } \
        } \
        (RET) = filc_as; \
    } while (0)

int vfprintf(FILE *fp, const char *fmt, va_list ap)
{
    int r;

    (void)fp->fd;
    FILC_VFMT(fp, 0, 0, ap, r);
    return r;
}

int vprintf(const char *fmt, va_list ap)
{
    int r;

    (void)stdout->fd;
    FILC_VFMT(stdout, 0, 0, ap, r);
    return r;
}

int vsprintf(char *buf, const char *fmt, va_list ap)
{
    int r;

    FILC_VFMT(0, buf, ~(unsigned long)0, ap, r);
    return r;
}

int vsnprintf(char *buf, unsigned long n, const char *fmt, va_list ap)
{
    int r;

    FILC_VFMT(0, buf, n, ap, r);
    return r;
}

static int filc_vas(char **strp, const char *fmt, va_list ap)
{
    int r;
    char *buf;

    buf = 0;
    (void)strp[0];
    FILC_VFMT_AT(0, 0, 0, ap, r, 1, &buf);
    if (r < 0)
        return -1;
    *strp = buf;
    return r;
}

static int filc_vd(int fd, const char *fmt, va_list ap)
{
    int r;
    char *buf;
    unsigned long put;

    buf = 0;
    FILC_VFMT_AT(0, 0, 0, ap, r, 1, &buf);
    if (r < 0)
        return -1;
    put = 0;
    while (put < (unsigned long)r) {
        long w = filc_syscall(1, fd, (long)(buf + put),
            (long)((unsigned long)r - put), 0, 0, 0);

        if (w < 0) {
            *__errno_location() = (int)-w;
            filc_free(buf, buf);
            return -1;
        }
        if (w == 0) {
            filc_free(buf, buf);
            return -1;
        }
        put += (unsigned long)w;
    }
    filc_free(buf, buf);
    return r;
}

int vasprintf(char **strp, const char *fmt, va_list ap)
{
    return filc_vas(strp, fmt, ap);
}

int asprintf(char **strp, const char *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = filc_vas(strp, fmt, ap);
    va_end(ap);
    return r;
}

int vdprintf(int fd, const char *fmt, va_list ap)
{
    return filc_vd(fd, fmt, ap);
}

int dprintf(int fd, const char *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = filc_vd(fd, fmt, ap);
    va_end(ap);
    return r;
}

void flockfile(FILE *fp)
{
    struct FilcFile *f = fp;

    /* The fd load is the null check. An unused load is deleted, and the
     * uninstrumented lock would then write through a null pointer. */
    if (f->fd < -1)
        return;
    (void)filc_io_lock(&f->lock_owner, &f->lock_depth, 1);
}

int ftrylockfile(FILE *fp)
{
    struct FilcFile *f = fp;

    if (f->fd < -1)
        return 9;
    return filc_io_lock(&f->lock_owner, &f->lock_depth, 0);
}

void funlockfile(FILE *fp)
{
    struct FilcFile *f = fp;

    if (f->fd < -1)
        return;
    filc_io_unlock(&f->lock_owner, &f->lock_depth);
}

static long filc_io_delim(char **lineptr, unsigned long *np, int delim,
    struct FilcFile *fp)
{
    char *line;
    unsigned long cap, len, i, nn;
    unsigned char sink;
    int c;
    char *p;

    (void)fp->fd;
    if (!lineptr || !np) {
        *__errno_location() = 22;
        return -1;
    }
    line = *lineptr;
    cap = *np;
    sink = 0;
    if (line) {
        for (i = 0; i < cap; i++)
            sink |= ((unsigned char *)line)[i];
    }
    (void)sink;
    len = 0;
    for (;;) {
        c = filc_io_get(fp);
        if (c < 0)
            break;
        if (len + 2 > cap) {
            nn = cap ? cap * 2 : 16;
            if (nn < len + 2)
                nn = len + 2;
            if (line)
                p = filc_realloc(line, line, nn);
            else
                p = filc_malloc(nn);
            if (!p) {
                *__errno_location() = 12;
                return -1;
            }
            line = p;
            cap = nn;
            *lineptr = line;
            *np = cap;
        }
        line[len++] = (char)c;
        if (c == delim)
            break;
    }
    if (len == 0)
        return -1;
    line[len] = 0;
    *lineptr = line;
    *np = cap;
    return (long)len;
}

long getdelim(char **lineptr, unsigned long *n, int delim, FILE *fp)
{
    return filc_io_delim(lineptr, n, delim, fp);
}

long getline(char **lineptr, unsigned long *n, FILE *fp)
{
    return filc_io_delim(lineptr, n, '\n', fp);
}

int printf(const char *fmt, ...)
{
    int r;

    (void)stdout->fd;
    FILC_RUN_FORMAT(stdout, 0, 0, r);
    return r;
}

int vfscanf(FILE *fp, const char *fmt, va_list ap)
{
    int r;

    (void)fp->fd;
    FILC_VSCAN(fp, 0, ap, r);
    return r;
}

int vscanf(const char *fmt, va_list ap)
{
    int r;

    (void)stdin->fd;
    FILC_VSCAN(stdin, 0, ap, r);
    return r;
}

int vsscanf(const char *s, const char *fmt, va_list ap)
{
    int r;

    (void)*s;
    FILC_VSCAN(0, s, ap, r);
    return r;
}

int __isoc99_vfscanf(FILE *fp, const char *fmt, va_list ap)
{
    int r;

    (void)fp->fd;
    FILC_VSCAN(fp, 0, ap, r);
    return r;
}

int __isoc99_vscanf(const char *fmt, va_list ap)
{
    int r;

    (void)stdin->fd;
    FILC_VSCAN(stdin, 0, ap, r);
    return r;
}

int __isoc99_vsscanf(const char *s, const char *fmt, va_list ap)
{
    int r;

    (void)*s;
    FILC_VSCAN(0, s, ap, r);
    return r;
}

int scanf(const char *fmt, ...)
{
    int r;

    (void)stdin->fd;
    FILC_RUN_SCAN(stdin, 0, r);
    return r;
}

int fputc(int c, FILE *fp)
{
    return filc_io_putc(fp, c);
}

int putc(int c, FILE *fp)
{
    return filc_io_putc(fp, c);
}

int fputc_unlocked(int c, FILE *fp)
{
    return filc_io_putc(fp, c);
}

int putc_unlocked(int c, FILE *fp)
{
    return filc_io_putc(fp, c);
}

int fputs(const char *s, FILE *fp)
{
    (void)*s;
    while (*s) {
        if (filc_io_put(fp, *s++) < 0)
            return -1;
    }
    return 0;
}

int putchar(int c)
{
    return filc_io_putc(stdout, c);
}

int putchar_unlocked(int c)
{
    return filc_io_putc(stdout, c);
}

int puts(const char *s)
{
    (void)*s;
    while (*s) {
        if (filc_io_put(stdout, *s++) < 0)
            return -1;
    }
    if (filc_io_put(stdout, '\n') < 0)
        return -1;
    return 0;
}

int getchar(void)
{
    return filc_io_get(stdin);
}

int getchar_unlocked(void)
{
    return filc_io_get(stdin);
}

char *fgets(char *s, int n, FILE *fp)
{
    int i = 0;
    int c;

    if (n < 1) {
        *__errno_location() = 22;
        return 0;
    }
    if (n == 1) {
        s[0] = 0;
        return s;
    }
    while (i < n - 1) {
        c = filc_io_get(fp);
        if (c < 0)
            break;
        s[i++] = (char)c;
        if (c == '\n')
            break;
    }
    if (i == 0)
        return 0;
    s[i] = 0;
    return s;
}

int ungetc(int c, FILE *fp)
{
    if (c < 0)
        return -1;
    filc_io_unget(fp, (unsigned char)c);
    return (unsigned char)c;
}

static int filc_setv(FILE *fp, char *buf, int mode, unsigned long size)
{
    (void)fp->fd;
    if (mode != 0 && mode != 1 && mode != 2) {
        *__errno_location() = 22;
        return -1;
    }
    if (buf && size)
        (void)buf[0];
    (void)size;
    return 0;
}

int setvbuf(FILE *fp, char *buf, int mode, unsigned long size)
{
    return filc_setv(fp, buf, mode, size);
}

void setbuf(FILE *fp, char *buf)
{
    filc_setv(fp, buf, buf ? 0 : 2, buf ? 8192 : 0);
}

int fgetpos(FILE *fp, void *pos)
{
    unsigned char *p = pos;
    struct FilcFile *f = fp;
    long off;
    int i;

    off = filc_syscall(8, f->fd, 0, 1, 0, 0, 0);
    if (off < 0) {
        *__errno_location() = (int)-off;
        return -1;
    }
    if ((f->flags & FILC_FF_UNGOT) && off > 0)
        off--;
    for (i = 0; i < 16; i++)
        p[i] = 0;
    for (i = 0; i < 8; i++)
        p[i] = (unsigned char)((unsigned long)off >> (8 * i));
    return 0;
}

int fsetpos(FILE *fp, const void *pos)
{
    const unsigned char *p = pos;
    unsigned long off = 0;
    int i;

    for (i = 0; i < 8; i++)
        off |= (unsigned long)p[i] << (8 * i);
    if (filc_io_seek(fp, (long)off, 0) < 0)
        return -1;
    return 0;
}

int rename(const char *old, const char *new)
{
    int r;

    filc_io_cstr(old);
    filc_io_cstr(new);
    r = (int)filc_syscall(82, (long)old, (long)new, 0, 0, 0, 0);
    if (r < 0) {
        *__errno_location() = -r;
        return -1;
    }
    return 0;
}

FILE *freopen(const char *path, const char *mode, FILE *fp)
{
    struct FilcFile *f = fp;
    struct FilcFile *n;
    int st = f->flags & FILC_FF_STATIC;
    int fd = f->fd;

    n = filc_io_open(path, mode);
    if (!n)
        return 0;
    /* Leave 0, 1, and 2 open. The FILE switches to the new descriptor.
     * Closing them would make a later write(1) or read(0) fail. */
    if (fd > 2)
        filc_syscall(3, fd, 0, 0, 0, 0, 0);
    f->fd = n->fd;
    f->flags = n->flags | (st ? FILC_FF_STATIC : 0);
    f->ungot = 0;
    filc_free(n, n);
    return f;
}

extern char *filc_errstr(int err);

static int filc_io_write(FILE *fp, const char *s)
{
    if (!s)
        return 0;
    while (*s) {
        if (filc_io_put(fp, *s++) < 0)
            return -1;
    }
    return 0;
}

void perror(const char *s)
{
    char *m;
    int e = *__errno_location();

    if (s && *s) {
        filc_io_write(stderr, s);
        filc_io_write(stderr, ": ");
    }
    m = filc_errstr(e);
    if (m)
        filc_io_write(stderr, m);
    filc_io_put(stderr, '\n');
}

static unsigned filc_tmp_n;

static void filc_tmp_name(char *buf)
{
    unsigned long pid;
    unsigned n;
    int i;

    pid = (unsigned long)filc_syscall(39, 0, 0, 0, 0, 0, 0);
    n = ++filc_tmp_n;
    buf[0] = '/'; buf[1] = 't'; buf[2] = 'm'; buf[3] = 'p'; buf[4] = '/';
    buf[5] = 'f'; buf[6] = 'c'; buf[7] = '-';
    for (i = 13; i >= 8; i--) {
        buf[i] = (char)('0' + pid % 10);
        pid /= 10;
    }
    buf[14] = '-';
    for (i = 18; i >= 15; i--) {
        buf[i] = (char)('0' + n % 10);
        n /= 10;
    }
    buf[19] = 0;
}

char *tmpnam(char *s)
{
    static char store[20];
    char *p = s ? s : store;

    filc_tmp_name(p);
    return p;
}

FILE *tmpfile(void)
{
    char name[20];
    int fd, tries;
    struct FilcFile *fp;

    for (tries = 0; tries < 32; tries++) {
        filc_tmp_name(name);
        fd = (int)filc_syscall(2, (long)name, 2 | 64 | 128, 0600, 0, 0, 0);
        if (fd >= 0) {
            filc_syscall(87, (long)name, 0, 0, 0, 0, 0);
            fp = filc_malloc(sizeof *fp);
            if (!fp) {
                filc_syscall(3, fd, 0, 0, 0, 0, 0);
                *__errno_location() = 12;
                return 0;
            }
            fp->fd = fd;
            fp->flags = FILC_FF_READ | FILC_FF_WRITE;
            fp->ungot = 0;
            fp->lock_owner = 0;
            fp->lock_depth = 0;
            return fp;
        }
    }
    *__errno_location() = fd < 0 ? -fd : 17;
    return 0;
}

#endif

#ifdef FILC_LIBC_fs
#include <limits.h>
#include <sys/stat.h>
#include <sys/statvfs.h>
#include <sys/time.h>
#include <unistd.h>

extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);
extern int *__errno_location(void);

static void filc_fs_cstr(const char *s)
{
    while (*s)
        s++;
}

static void filc_fs_touch(unsigned char *b, unsigned long n)
{
    unsigned long i;
    unsigned char sink;

    for (i = 0; i < n; i++) {
        sink = b[i];
        b[i] = sink;
    }
}

static long filc_fs_ret(long r)
{
    if (r < 0) {
        *__errno_location() = (int)-r;
        return -1;
    }
    return r;
}

int access(const char *path, int mode)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(21, (long)path, mode, 0, 0, 0, 0));
}

int chdir(const char *path)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(80, (long)path, 0, 0, 0, 0, 0));
}

int chmod(const char *path, mode_t mode)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(90, (long)path, (long)mode, 0, 0, 0, 0));
}

int stat(const char *path, struct stat *buf)
{
    filc_fs_cstr(path);
    filc_fs_touch((unsigned char *)buf, sizeof *buf);
    return (int)filc_fs_ret(filc_syscall(4, (long)path, (long)buf, 0, 0, 0, 0));
}

int fstat(int fd, struct stat *buf)
{
    filc_fs_touch((unsigned char *)buf, sizeof *buf);
    return (int)filc_fs_ret(filc_syscall(5, fd, (long)buf, 0, 0, 0, 0));
}

int mkdirat(int fd, const char *path, mode_t mode)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(258, fd, (long)path, (long)mode, 0, 0, 0));
}

int openat(int fd, const char *path, int flags, unsigned mode)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(257, fd, (long)path, flags, (long)mode, 0, 0));
}

ssize_t readlink(const char *path, char *buf, size_t n)
{
    filc_fs_cstr(path);
    filc_fs_touch((unsigned char *)buf, n);
    return (ssize_t)filc_fs_ret(filc_syscall(89, (long)path, (long)buf, (long)n, 0, 0, 0));
}

int unlinkat(int fd, const char *path, int flag)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(263, fd, (long)path, flag, 0, 0, 0));
}

int lstat(const char *path, struct stat *buf)
{
    filc_fs_cstr(path);
    filc_fs_touch((unsigned char *)buf, sizeof *buf);
    return (int)filc_fs_ret(filc_syscall(6, (long)path, (long)buf, 0, 0, 0, 0));
}

/* x86_64 struct stat and struct stat64 are both 144 bytes, and the
 * kernel stat syscalls already fill that layout. */
int stat64(const char *path, struct stat *buf)
{
    filc_fs_cstr(path);
    filc_fs_touch((unsigned char *)buf, sizeof *buf);
    return (int)filc_fs_ret(filc_syscall(4, (long)path, (long)buf, 0, 0, 0, 0));
}

int fstat64(int fd, struct stat *buf)
{
    filc_fs_touch((unsigned char *)buf, sizeof *buf);
    return (int)filc_fs_ret(filc_syscall(5, fd, (long)buf, 0, 0, 0, 0));
}

int lstat64(const char *path, struct stat *buf)
{
    filc_fs_cstr(path);
    filc_fs_touch((unsigned char *)buf, sizeof *buf);
    return (int)filc_fs_ret(filc_syscall(6, (long)path, (long)buf, 0, 0, 0, 0));
}

int fchmod(int fd, mode_t mode)
{
    return (int)filc_fs_ret(filc_syscall(91, fd, (long)mode, 0, 0, 0, 0));
}

int fstatat(int fd, const char *path, struct stat *buf, int flag)
{
    filc_fs_cstr(path);
    filc_fs_touch((unsigned char *)buf, sizeof *buf);
    return (int)filc_fs_ret(filc_syscall(262, fd, (long)path, (long)buf, flag, 0, 0));
}

int mkdir(const char *path, mode_t mode)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(83, (long)path, (long)mode, 0, 0, 0, 0));
}

int unlink(const char *path)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(87, (long)path, 0, 0, 0, 0, 0));
}

int rmdir(const char *path)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(84, (long)path, 0, 0, 0, 0, 0));
}

ssize_t readlinkat(int fd, const char *path, char *buf, size_t n)
{
    filc_fs_cstr(path);
    filc_fs_touch((unsigned char *)buf, n);
    return (ssize_t)filc_fs_ret(filc_syscall(267, fd, (long)path, (long)buf, (long)n, 0, 0));
}

int faccessat(int fd, const char *path, int mode, int flag)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(439, fd, (long)path, mode, flag, 0, 0));
}

extern void *filc_malloc(unsigned long n);
extern void filc_free(void *lower, void *ptr);

static char *filc_fs_getcwd_alloc(void)
{
    unsigned long n = 256;

    for (;;) {
        char *p = filc_malloc(n);
        long r;

        if (!p) {
            *__errno_location() = 12;
            return 0;
        }
        filc_fs_touch((unsigned char *)p, n);
        r = filc_syscall(79, (long)p, (long)n, 0, 0, 0, 0);
        if (r >= 0)
            return p;
        filc_free(p, p);
        if ((int)-r != 34 || n >= 65536) {
            *__errno_location() = (int)-r;
            return 0;
        }
        n *= 2;
    }
}

char *getcwd(char *buf, size_t n)
{
    long r;
    int owned = 0;

    if (!buf) {
        if (n == 0)
            return filc_fs_getcwd_alloc();
        buf = filc_malloc(n);
        if (!buf) {
            *__errno_location() = 12;
            return 0;
        }
        owned = 1;
    } else if (n == 0) {
        *__errno_location() = 22;
        return 0;
    }
    filc_fs_touch((unsigned char *)buf, n);
    r = filc_syscall(79, (long)buf, (long)n, 0, 0, 0, 0);
    if (r < 0) {
        if (owned)
            filc_free(buf, buf);
        *__errno_location() = (int)-r;
        return 0;
    }
    return buf;
}

static void filc_fs_procfd(char *out, int fd)
{
    char rev[16];
    int i, n;
    const char *pre = "/proc/self/fd/";
    char *p = out;

    while (*pre)
        *p++ = *pre++;
    if (fd <= 0) {
        *p++ = '0';
        *p = 0;
        return;
    }
    n = 0;
    while (fd > 0 && n < 16) {
        rev[n++] = (char)('0' + fd % 10);
        fd /= 10;
    }
    for (i = n - 1; i >= 0; i--)
        *p++ = rev[i];
    *p = 0;
}

static void filc_fs_copy(char *dst, const char *src, unsigned long n)
{
    unsigned long i;

    for (i = 0; i < n; i++)
        dst[i] = src[i];
}

/* resolved NULL allocates. 010000000|02000000 is O_PATH|O_CLOEXEC.
 * -100 is AT_FDCWD. The proc fd link is the canonical path. */
static char *filc_fs_real(const char *path, char *resolved)
{
    char proc[32];
    char tmp[PATH_MAX];
    int fd;
    long n;
    char *out;

    filc_fs_cstr(path);
    if (resolved)
        filc_fs_touch((unsigned char *)resolved, PATH_MAX);
    fd = (int)filc_syscall(257, (long)-100, (long)path,
        (long)(010000000 | 02000000), 0, 0, 0);
    if (fd < 0) {
        *__errno_location() = -fd;
        return 0;
    }
    filc_fs_procfd(proc, fd);
    n = filc_syscall(89, (long)proc, (long)tmp, (long)sizeof tmp, 0, 0, 0);
    filc_syscall(3, fd, 0, 0, 0, 0, 0);
    if (n < 0) {
        *__errno_location() = (int)-n;
        return 0;
    }
    if (n >= PATH_MAX) {
        *__errno_location() = 36;
        return 0;
    }
    tmp[n] = 0;
    if (resolved) {
        filc_fs_copy(resolved, tmp, (unsigned long)n + 1);
        return resolved;
    }
    out = filc_malloc((unsigned long)n + 1);
    if (!out) {
        *__errno_location() = 12;
        return 0;
    }
    filc_fs_copy(out, tmp, (unsigned long)n + 1);
    return out;
}

int link(const char *from, const char *to)
{
    filc_fs_cstr(from);
    filc_fs_cstr(to);
    return (int)filc_fs_ret(filc_syscall(86, (long)from, (long)to, 0, 0, 0, 0));
}

int linkat(int fromfd, const char *from, int tofd, const char *to, int flags)
{
    filc_fs_cstr(from);
    filc_fs_cstr(to);
    return (int)filc_fs_ret(filc_syscall(265, fromfd, (long)from, tofd,
        (long)to, flags, 0));
}

int symlink(const char *from, const char *to)
{
    filc_fs_cstr(from);
    filc_fs_cstr(to);
    return (int)filc_fs_ret(filc_syscall(88, (long)from, (long)to, 0, 0, 0, 0));
}

char *realpath(const char *name, char *resolved)
{
    return filc_fs_real(name, resolved);
}

char *canonicalize_file_name(const char *path)
{
    return filc_fs_real(path, 0);
}

int symlinkat(const char *from, int tofd, const char *to)
{
    filc_fs_cstr(from);
    filc_fs_cstr(to);
    return (int)filc_fs_ret(filc_syscall(266, (long)from, tofd, (long)to, 0, 0, 0));
}

int renameat(int oldfd, const char *old, int newfd, const char *new)
{
    filc_fs_cstr(old);
    filc_fs_cstr(new);
    return (int)filc_fs_ret(filc_syscall(264, oldfd, (long)old, newfd, (long)new, 0, 0));
}

int renameat2(int oldfd, const char *old, int newfd, const char *newpath,
    unsigned flags)
{
    filc_fs_cstr(old);
    filc_fs_cstr(newpath);
    return (int)filc_fs_ret(filc_syscall(316, oldfd, (long)old, newfd,
        (long)newpath, (long)flags, 0));
}

/* Syscall 268 ignores AT_SYMLINK_NOFOLLOW and chmods the target.
 * 0x100 is that flag. A symlink gets EOPNOTSUPP and is left alone. */
int fchmodat(int fd, const char *path, mode_t mode, int flags)
{
    filc_fs_cstr(path);
    if (flags & ~0x100) {
        *__errno_location() = 22;
        return -1;
    }
    if (flags & 0x100) {
        struct stat st;
        long r;

        filc_fs_touch((unsigned char *)&st, sizeof st);
        r = filc_syscall(262, fd, (long)path, (long)&st, 0x100, 0, 0);
        if (r < 0) {
            *__errno_location() = (int)-r;
            return -1;
        }
        if (S_ISLNK(st.st_mode)) {
            *__errno_location() = 95;
            return -1;
        }
    }
    return (int)filc_fs_ret(filc_syscall(268, fd, (long)path, (long)mode, 0, 0, 0));
}

int chown(const char *path, uid_t uid, gid_t gid)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(92, (long)path, (long)uid, (long)gid, 0, 0, 0));
}

int lchown(const char *path, uid_t uid, gid_t gid)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(94, (long)path, (long)uid, (long)gid, 0, 0, 0));
}

int fchownat(int fd, const char *path, uid_t uid, gid_t gid, int flags)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(260, fd, (long)path, (long)uid, (long)gid, flags, 0));
}

int truncate(const char *path, off_t length)
{
    filc_fs_cstr(path);
    return (int)filc_fs_ret(filc_syscall(76, (long)path, (long)length, 0, 0, 0, 0));
}

/* A null path updates fd. A null times array means both stamps are now.
 * Syscall 280. futimens is that call with a null path and flags 0. */
int utimensat(int fd, const char *path, const struct timespec times[2],
    int flags)
{
    if (path)
        filc_fs_cstr(path);
    if (times)
        filc_fs_touch((unsigned char *)times, sizeof(struct timespec) * 2);
    return (int)filc_fs_ret(filc_syscall(280, fd, (long)path, (long)times,
        flags, 0, 0));
}

int futimens(int fd, const struct timespec times[2])
{
    if (times)
        filc_fs_touch((unsigned char *)times, sizeof(struct timespec) * 2);
    return (int)filc_fs_ret(filc_syscall(280, fd, 0, (long)times, 0, 0, 0));
}

/* A null times array means both stamps are now. Two timevals are 32 bytes. */
int utimes(const char *path, const struct timeval *times)
{
    filc_fs_cstr(path);
    if (times)
        filc_fs_touch((unsigned char *)times, sizeof(struct timeval) * 2);
    return (int)filc_fs_ret(filc_syscall(132, (long)path, (long)times, 0, 0, 0, 0));
}

/* Kernel statfs. 120 bytes on this abi. The two fsid words pack with
 * the second in the high half. Bit 0x20 is ST_VALID, not a mount option. */
struct filc_kfs {
    long f_type;
    long f_bsize;
    unsigned long f_blocks;
    unsigned long f_bfree;
    unsigned long f_bavail;
    unsigned long f_files;
    unsigned long f_ffree;
    unsigned f_fsid0;
    unsigned f_fsid1;
    long f_namelen;
    long f_frsize;
    long f_flags;
    long spare[4];
};

static void filc_fs_vfs_store(struct statvfs *buf, const struct filc_kfs *k)
{
    int i;

    buf->f_bsize = (unsigned long)k->f_bsize;
    buf->f_frsize = (unsigned long)k->f_frsize;
    buf->f_blocks = k->f_blocks;
    buf->f_bfree = k->f_bfree;
    buf->f_bavail = k->f_bavail;
    buf->f_files = k->f_files;
    buf->f_ffree = k->f_ffree;
    buf->f_favail = k->f_ffree;
    buf->f_fsid = ((unsigned long)k->f_fsid1 << 32) | (unsigned long)k->f_fsid0;
    buf->f_flag = (unsigned long)k->f_flags & ~(unsigned long)0x20;
    buf->f_namemax = (unsigned long)k->f_namelen;
    buf->f_type = (unsigned int)k->f_type;
    for (i = 0; i < 5; i++)
        buf->__f_spare[i] = 0;
}

int statvfs(const char *path, struct statvfs *buf)
{
    struct filc_kfs k;
    long r;

    filc_fs_cstr(path);
    filc_fs_touch((unsigned char *)buf, sizeof *buf);
    filc_fs_touch((unsigned char *)&k, sizeof k);
    r = filc_syscall(137, (long)path, (long)&k, 0, 0, 0, 0);
    if (r < 0) {
        *__errno_location() = (int)-r;
        return -1;
    }
    filc_fs_vfs_store(buf, &k);
    return 0;
}

int fstatvfs(int fd, struct statvfs *buf)
{
    struct filc_kfs k;
    long r;

    filc_fs_touch((unsigned char *)buf, sizeof *buf);
    filc_fs_touch((unsigned char *)&k, sizeof k);
    r = filc_syscall(138, fd, (long)&k, 0, 0, 0, 0);
    if (r < 0) {
        *__errno_location() = (int)-r;
        return -1;
    }
    filc_fs_vfs_store(buf, &k);
    return 0;
}

static const char filc_fs_alpha[] =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

static void filc_fs_xxx(char *p)
{
    int i;

    for (i = 0; i < 6; i++)
        p[i] = 'X';
}

/* Six random bytes. Syscall 318, then /dev/urandom if that is missing. */
static int filc_fs_rand6(unsigned char *out)
{
    unsigned long got;
    long r;
    int fd;

    filc_fs_touch(out, 6);
    got = 0;
    while (got < 6) {
        r = filc_syscall(318, (long)(out + got), (long)(6 - got), 0, 0, 0, 0);
        if (r <= 0)
            break;
        got += (unsigned long)r;
    }
    if (got == 6)
        return 0;
    fd = (int)filc_syscall(2, (long)"/dev/urandom", 02000000, 0, 0, 0, 0);
    if (fd < 0)
        return -1;
    got = 0;
    while (got < 6) {
        r = filc_syscall(0, fd, (long)(out + got), (long)(6 - got), 0, 0, 0);
        if (r <= 0) {
            filc_syscall(3, fd, 0, 0, 0, 0, 0);
            return -1;
        }
        got += (unsigned long)r;
    }
    filc_syscall(3, fd, 0, 0, 0, 0, 0);
    return 0;
}

/* The six X characters sit just before the suffix. 02000, 02000000, and
 * 04010000 are O_APPEND, O_CLOEXEC, and O_SYNC. A directory uses mkdir. */
static int filc_fs_mk(char *template, int suffixlen, int flags, int dir)
{
    unsigned long n, xat, i;
    int attempt;
    unsigned char rnd[6];
    char *xs;

    n = 0;
    while (template[n])
        n++;
    if (suffixlen < 0 || (unsigned long)suffixlen > n
        || n - (unsigned long)suffixlen < 6) {
        *__errno_location() = 22;
        return -1;
    }
    xat = n - (unsigned long)suffixlen - 6;
    xs = template + xat;
    for (i = 0; i < 6; i++) {
        if (xs[i] != 'X') {
            *__errno_location() = 22;
            return -1;
        }
    }
    if (!dir && (flags & ~(02000 | 02000000 | 04010000))) {
        *__errno_location() = 22;
        return -1;
    }
    for (attempt = 0; attempt < 128; attempt++) {
        if (filc_fs_rand6(rnd) != 0) {
            filc_fs_xxx(xs);
            *__errno_location() = 5;
            return -1;
        }
        for (i = 0; i < 6; i++)
            xs[i] = filc_fs_alpha[rnd[i] % (sizeof filc_fs_alpha - 1)];
        if (dir) {
            long r = filc_syscall(83, (long)template, 0700, 0, 0, 0, 0);
            if (r == 0)
                return 0;
            if (r != -17) {
                filc_fs_xxx(xs);
                *__errno_location() = (int)-r;
                return -1;
            }
        } else {
            long r = filc_syscall(2, (long)template,
                (long)(02 | 0100 | 0200 | flags), 0600, 0, 0, 0);
            if (r >= 0)
                return (int)r;
            if (r != -17) {
                filc_fs_xxx(xs);
                *__errno_location() = (int)-r;
                return -1;
            }
        }
    }
    filc_fs_xxx(xs);
    *__errno_location() = 17;
    return -1;
}

int mkstemp(char *template)
{
    return filc_fs_mk(template, 0, 0, 0);
}

int mkstemps(char *template, int suffixlen)
{
    return filc_fs_mk(template, suffixlen, 0, 0);
}

int mkostemp(char *template, int flags)
{
    return filc_fs_mk(template, 0, flags, 0);
}

int mkostemps(char *template, int suffixlen, int flags)
{
    return filc_fs_mk(template, suffixlen, flags, 0);
}

char *mkdtemp(char *template)
{
    if (filc_fs_mk(template, 0, 0, 1) != 0)
        return 0;
    return template;
}
#endif
