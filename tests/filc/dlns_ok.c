extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);
extern int dlclose(void *);
extern char *dlerror(void);
extern long write(int, const void *, unsigned long);

int main(int argc, char **argv)
{
    void *h, *p;
    int (*f)(void);
    int (*add)(int);
    int *v;
    char b;

    if (argc < 2)
        return 2;
    if (dlerror())
        return 3;
    h = dlopen(argv[1], 2);
    if (!h)
        return 4;
    if (dlerror())
        return 5;
    f = dlsym(h, "filc_dl_answer");
    if (!f || f() != 7)
        return 6;
    add = dlsym(h, "filc_dl_add");
    if (!add || add(3) != 4)
        return 7;
    v = dlsym(h, "filc_dl_value");
    if (!v || *v != 7)
        return 8;
    if (dlsym(h, "filc_check"))
        return 9;
    p = dlsym(0, "filc_dl_answer");
    if (!p)
        return 10;
    b = '7';
    if (write(1, &b, 1) != 1)
        return 11;
    if (dlclose(h))
        return 12;
    return 0;
}
