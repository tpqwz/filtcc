extern void *malloc(unsigned long);
extern unsigned long strtoul(const char *, char **, int);

int main(void)
{
    char *p = malloc(4);
    p[0] = '1';
    p[1] = '2';
    p[2] = '3';
    p[3] = '4';
    (void)strtoul(p, 0, 10);
    return 0;
}
