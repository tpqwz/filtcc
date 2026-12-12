extern void *malloc(unsigned long);
extern unsigned long strxfrm(char *, const char *, unsigned long);

int main(void)
{
    char *p = malloc(4);
    p[0] = 'h';
    p[1] = 'i';
    p[2] = 'h';
    p[3] = 'i';
    (void)strxfrm(0, p, 0);
    return 0;
}
