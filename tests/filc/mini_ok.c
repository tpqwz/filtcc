/* A libc body, compiled -filc -nostdlib. The name strlen is not
 * redirected at the host wrapper. */
unsigned long strlen(const char *s)
{
    unsigned long n = 0;
    while (s[n])
        n++;
    return n;
}

extern long write(int, const void *, unsigned long);
extern void exit(int);

/* The kernel enters _start with the stack 16-byte aligned. A C
 * function expects the alignment a call would have left. */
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
    if (strlen(msg) != 3)
        exit(2);
    write(1, msg, 3);
    exit(0);
}
