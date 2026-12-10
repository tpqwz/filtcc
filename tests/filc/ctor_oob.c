/* A constructor is checked. One byte past a 4-byte object aborts
 * before main writes. */
extern void *malloc(unsigned long);
extern long write(int, const void *, unsigned long);

__attribute__((constructor)) static void bad(void)
{
    char *p = malloc(4);
    p[4] = 1;
}

int main(void)
{
    write(1, "no\n", 3);
    return 0;
}
