void *malloc(unsigned long);
long pathconf(const char *, int);

int main(void)
{
    char *p = malloc(4);

    p[0] = 'a';
    p[1] = 'a';
    p[2] = 'a';
    p[3] = 'a';
    pathconf(p, 3);
    return 0;
}
