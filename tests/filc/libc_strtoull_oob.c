extern void *malloc(unsigned long);
extern unsigned long long strtoull(const char *, char **, int);

int main(void)
{
    char *p = malloc(4);
    p[0] = '1';
    p[1] = '2';
    p[2] = '3';
    p[3] = '4';
    (void)strtoull(p, 0, 10);
    return 0;
}
