extern void *dlopen(const char *, int);
extern char *dlerror(void);

static int has(const char *s, const char *t)
{
    int i, j;

    if (!s)
        return 0;
    for (i = 0; s[i]; i++) {
        for (j = 0; t[j] && s[i + j] == t[j]; j++)
            ;
        if (!t[j])
            return 1;
    }
    return 0;
}

int main(int argc, char **argv)
{
    void *h;
    char *e;

    if (argc < 2)
        return 2;
    h = dlopen(argv[1], 2);
    if (h)
        return 3;
    e = dlerror();
    if (!has(e, "needs another library"))
        return 4;
    return 0;
}
