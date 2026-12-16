extern void *malloc(unsigned long);
extern double strtod_l(const char *, char **, void *);

int main(void)
{
    char *p = malloc(4);

    p[0] = '1';
    p[1] = '2';
    p[2] = '3';
    p[3] = '4';
    (void)strtod_l(p, 0, (void *)1);
    return 0;
}
