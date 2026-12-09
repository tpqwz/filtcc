/* write and exit_group through the runtime, not host libc. */
extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);

asm(
    ".globl _start\n"
    "_start:\n"
    "xor %rbp, %rbp\n"
    "and $-16, %rsp\n"
    "call filc_main\n"
);

void filc_main(void)
{
    static const char msg[] = "hi\n";
    long n;
    n = filc_syscall(1, 1, (long)msg, 3, 0, 0, 0);
    if (n != 3)
        filc_syscall(231, 2, 0, 0, 0, 0, 0);
    filc_syscall(231, 0, 0, 0, 0, 0, 0);
}
