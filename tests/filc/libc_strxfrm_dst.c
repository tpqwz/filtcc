extern void *malloc(unsigned long);
extern unsigned long strxfrm(char *, const char *, unsigned long);

int main(void)
{
    char *p = malloc(1);
    p[0] = 0;
    (void)strxfrm(p, "ab", 2);
    return 0;
}
