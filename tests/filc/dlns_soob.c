extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);

int main(int argc, char **argv)
{
    void (*f)(void);
    void *h;

    if (argc < 2)
        return 2;
    h = dlopen(argv[1], 2);
    if (!h)
        return 3;
    f = dlsym(h, "filc_dl_oob");
    if (!f)
        return 4;
    f();
    return 0;
}
