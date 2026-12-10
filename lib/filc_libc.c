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
