extern void *malloc(unsigned long);
extern long double strtold(const char *, char **);

int main(void)
{
    char *p = malloc(4);
    p[0] = '1';
    p[1] = '2';
    p[2] = '3';
    p[3] = '4';
    (void)strtold(p, 0);
    return 0;
}
