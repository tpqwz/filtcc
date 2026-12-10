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

long write(int fd, const void *buf, unsigned long n)
{
    const unsigned char *b = buf;
    unsigned long i;
    unsigned char sink;
    sink = 0;
    for (i = 0; i < n; i++)
        sink |= b[i];
    (void)sink;
    return filc_syscall(1, fd, (long)buf, (long)n, 0, 0, 0);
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

int open(const char *path, int flags, unsigned mode)
{
    const char *s = path;
    while (*s)
        s++;
    return (int)filc_syscall(2, (long)path, flags, (long)mode, 0, 0, 0);
}
#endif

#ifdef FILC_LIBC_read
extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);

long read(int fd, void *buf, unsigned long n)
{
    unsigned char *b = buf;
    unsigned long i;
    unsigned char sink;
    for (i = 0; i < n; i++) {
        sink = b[i];
        b[i] = sink;
    }
    return filc_syscall(0, fd, (long)buf, (long)n, 0, 0, 0);
}
#endif

#ifdef FILC_LIBC_close
extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);

int close(int fd)
{
    return (int)filc_syscall(3, fd, 0, 0, 0, 0, 0);
}
#endif

#ifdef FILC_LIBC_lseek
extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);

long lseek(int fd, long offset, int whence)
{
    return filc_syscall(8, fd, offset, whence, 0, 0, 0);
}
#endif
