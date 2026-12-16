extern void *malloc(unsigned long);
extern long strtol_l(const char *, char **, int, void *);

int main(void)
{
    char *p = malloc(4);

    p[0] = '1';
    p[1] = '2';
    p[2] = '3';
    p[3] = '4';
    (void)strtol_l(p, 0, 10, (void *)1);
    return 0;
}
