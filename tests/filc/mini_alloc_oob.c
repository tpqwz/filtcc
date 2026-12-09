extern void *filc_malloc(unsigned long);
extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);

static void *heap_alloc(unsigned long n)
{
    return filc_malloc(n);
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
    p[4] = 1;
    filc_syscall(231, 0, 0, 0, 0, 0, 0);
}
