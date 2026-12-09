/* The program's malloc. Host libc is not on this link. */
extern void *filc_malloc(unsigned long);
extern void filc_free(void *, void *);
extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);

void *malloc(unsigned long n)
{
    return filc_malloc(n);
}

void free(void *p)
{
    if (p)
        filc_free(p, p);
}

unsigned long strlen(const char *s)
{
    unsigned long n = 0;
    while (s[n])
        n++;
    return n;
}

asm(
    ".globl _start\n"
    "_start:\n"
    "xor %rbp, %rbp\n"
    "and $-16, %rsp\n"
    "call filc_main\n"
);

void filc_main(void)
{
    char *p;
    p = malloc(4);
    if (!p || strlen("hi") != 2)
        filc_syscall(231, 2, 0, 0, 0, 0, 0);
    p[0] = 'h';
    p[1] = 'i';
    p[2] = '\n';
    p[3] = 0;
    if (strlen(p) != 3)
        filc_syscall(231, 3, 0, 0, 0, 0, 0);
    if (filc_syscall(1, 1, (long)p, 3, 0, 0, 0) != 3)
        filc_syscall(231, 4, 0, 0, 0, 0, 0);
    free(p);
    filc_syscall(231, 0, 0, 0, 0, 0, 0);
}
