extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
extern char *dlerror(void);

int main(int argc, char **argv)
{
    void *h, *p;
    char *e;

    if (argc < 2)
        return 2;
    h = dlopen(argv[1], 2);
    if (!h)
        return 3;
    p = dlsym(h, "no_such_symbol");
    if (p)
        return 4;
    e = dlerror();
    if (!e || !e[0])
        return 5;
    if (dlerror())
        return 6;
    return 0;
}
