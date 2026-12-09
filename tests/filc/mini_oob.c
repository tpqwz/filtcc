unsigned long strlen(const char *s)
{
    unsigned long n = 0;
    while (s[n])
        n++;
    return n;
}

extern void exit(int);

asm(
    ".globl _start\n"
    "_start:\n"
    "xor %rbp, %rbp\n"
    "and $-16, %rsp\n"
    "call filc_main\n"
);

void filc_main(void)
{
    char b[2];
    b[0] = 'a';
    b[1] = 'b';
    (void)strlen(b);
    exit(0);
}
