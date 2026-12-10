extern void *dlsym(void *, const char *);
extern char *dlerror(void);

int main(void)
{
    void *p;
    char *e;

    p = dlsym((void *)-1, "filc_dl_answer");
    if (p)
        return 2;
    e = dlerror();
    if (!e || !e[0])
        return 3;
    if (dlerror())
        return 4;
    return 0;
}
