extern void *malloc(unsigned long);
extern unsigned long strspn(const char *, const char *);

int main(void)
{
    char *p = malloc(4);
    p[0] = 'a';
    p[1] = 'a';
    p[2] = 'a';
    p[3] = 'a';
    (void)strspn(p, "a");
    return 0;
}
