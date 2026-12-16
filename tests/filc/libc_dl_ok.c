extern void *dlmopen(long, const char *, int);
extern void *dlvsym(void *, const char *, const char *);
extern int dladdr(const void *, void *);
extern int dladdr1(const void *, void *, void **, int);
extern int dlinfo(void *, int, void *);
extern int dl_iterate_phdr(int (*)(void *, unsigned long, void *), void *);
extern char *dlerror(void);
extern long write(int, const void *, unsigned long);

struct di {
    const char *fname;
    void *fbase;
    const char *sname;
    void *saddr;
};

struct sy {
    unsigned int name;
    unsigned char info;
    unsigned char other;
    unsigned short shndx;
    unsigned long value;
    unsigned long size;
};

struct pi {
    unsigned long addr;
    const char *name;
    const void *phdr;
    unsigned short phnum;
};

struct hit {
    const char *path;
    void *base;
    int n;
};

static int same(const char *a, const char *b)
{
    if (!a || !b)
        return 0;
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

static int see(void *info, unsigned long size, void *data)
{
    struct pi *p = info;
    struct hit *h = data;
    const char *a, *b;
    unsigned int pt;

    if (size != 64 || !p->name || !p->phdr)
        return 0;
    a = p->name;
    b = h->path;
    while (*a && *a == *b) {
        a++;
        b++;
    }
    if (*a || *b)
        return 0;
    pt = *(const unsigned int *)p->phdr;
    if (pt == 0xffffffffu)
        return 0;
    if (p->phnum == 7 && (void *)p->addr == h->base)
        h->n++;
    return 0;
}

int main(int argc, char **argv)
{
    void *(*mo)(long, const char *, int);
    void *(*vs)(void *, const char *, const char *);
    int (*da)(const void *, void *);
    int (*da1)(const void *, void *, void **, int);
    int (*inf)(void *, int, void *);
    int (*it)(int (*)(void *, unsigned long, void *), void *);
    void *h, *h2, *extra, *lm;
    int (*f)(void);
    int (*g)(void);
    struct di info;
    struct sy *sym;
    struct hit hit;
    unsigned char raw[32];
    unsigned char *base;
    long lmid;
    char msg[3];
    int i, x;
    const char *err;

    if (argc < 2)
        return 2;
    mo = dlmopen;
    vs = dlvsym;
    da = dladdr;
    da1 = dladdr1;
    inf = dlinfo;
    it = dl_iterate_phdr;

    h = mo(0, argv[1], 2);
    if (!h)
        return 3;
    f = vs(h, "filc_dl_answer", "GLIBC_2.2.5");
    if (!f || f() != 7)
        return 4;
    g = vs(h, "filc_dl_answer", "");
    if (g != f)
        return 5;
    if (vs(h, "no_such_filc_sym", "V"))
        return 6;
    err = dlerror();
    if (!err || !err[0])
        return 7;

    if (da(f, &info) != 1)
        return 8;
    if (!same(info.fname, argv[1]) || !same(info.sname, "filc_dl_answer"))
        return 9;
    if (info.saddr != (void *)f || !info.fbase)
        return 10;
    base = info.fbase;
    if (base[0] != 0x7f || base[1] != 'E' || base[2] != 'L' || base[3] != 'F')
        return 11;

    for (i = 0; i < 32; i++)
        raw[i] = 0x5a;
    if (da(&x, raw) != 0 || raw[0] != 0x5a || raw[31] != 0x5a)
        return 12;

    extra = 0;
    if (da1(f, &info, &extra, 1) != 1 || !extra)
        return 13;
    sym = extra;
    if (sym->size != 18)
        return 14;
    extra = 0;
    if (da1(f, &info, &extra, 2) != 1 || extra != h)
        return 15;

    lmid = 99;
    if (inf(h, 1, &lmid) != 0 || lmid != 0)
        return 16;
    lm = 0;
    if (inf(h, 2, &lm) != 0 || lm != h)
        return 17;
    lmid = 99;
    if (inf(h, 999, &lmid) != -1 || lmid != 99)
        return 18;
    err = dlerror();
    if (!same(err, "unsupported dlinfo request"))
        return 19;

    h2 = mo(-1, argv[1], 2);
    if (!h2 || h2 == h)
        return 20;
    if (mo(7, argv[1], 2))
        return 21;
    err = dlerror();
    if (!err || !err[0])
        return 22;

    hit.path = argv[1];
    hit.base = base;
    hit.n = 0;
    if (it(see, &hit) != 0 || hit.n != 1)
        return 23;

    msg[0] = 'o';
    msg[1] = 'k';
    msg[2] = '\n';
    if (write(1, msg, 3) != 3)
        return 24;
    return 0;
}
