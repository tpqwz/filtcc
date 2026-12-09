extern void *filc_malloc(unsigned long);
extern void filc_free(void *, void *);
extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);

/* Not named malloc: this binary still links host libc, and a global
 * malloc would replace glibc's during its own startup. */
static void *heap_alloc(unsigned long n)
{
    return filc_malloc(n);
}

static void heap_free(void *p)
{
    if (p)
        filc_free(p, p);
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
    p = heap_alloc(4);
    if (!p)
        filc_syscall(231, 2, 0, 0, 0, 0, 0);
    p[0] = 'h';
    p[1] = 'i';
    p[2] = '\n';
    p[3] = 0;
    if (filc_syscall(1, 1, (long)p, 3, 0, 0, 0) != 3)
        filc_syscall(231, 3, 0, 0, 0, 0, 0);
    heap_free(p);
    filc_syscall(231, 0, 0, 0, 0, 0, 0);
}
