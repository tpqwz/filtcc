extern void *malloc(unsigned long);
extern void *dlopen(const char *, int);

int main(void)
{
    char *p;

    p = malloc(4);
    if (!p)
        return 2;
    p[0] = '/';
    p[1] = 't';
    p[2] = 'm';
    p[3] = 'p';
    dlopen(p, 2);
    return 0;
}
