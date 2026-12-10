extern void *dlopen(const char *, int);
extern char *dlerror(void);

int main(int argc, char **argv)
{
    void *h;
    char *e;
    int i;

    if (argc < 2)
        return 2;
    for (i = 1; i < argc; i++) {
        h = dlopen(argv[i], 2);
        if (h)
            return 3;
        e = dlerror();
        if (!e || !e[0])
            return 4;
        if (dlerror())
            return 5;
    }
    return 0;
}
