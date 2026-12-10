extern void *dlopen(const char *, int);
extern void *dlsym(void *, const char *);

int main(int argc, char **argv)
{
    void *h;
    char *p;

    if (argc < 2)
        return 2;
    h = dlopen(argv[1], 2);
    if (!h)
        return 3;
    p = dlsym(h, "filc_dl_answer");
    if (!p)
        return 4;
    return p[0];
}
