extern void *dlopen(const char *, int);
extern char *dlerror(void);

int main(void)
{
    char *e;

    if (dlopen("/etc/passwd", 2))
        return 2;
    e = dlerror();
    if (!e)
        return 3;
    e[0] = 'x';
    return 0;
}
