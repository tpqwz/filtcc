#include <errno.h>

void *opendir(const char *);
void *fdopendir(int);
void *readdir(void *);
int readdir_r(void *, void *, void **);
int closedir(void *);
void seekdir(void *, long);
long telldir(void *);
void rewinddir(void *);
int scandir(const char *, void *, void *, void *);
int open(const char *, int, unsigned);
int strcmp(const char *, const char *);
void free(void *);
long write(int, const void *, unsigned long);

struct de {
    unsigned long ino;
    long off;
    unsigned short reclen;
    unsigned char type;
    char name[256];
};

typedef char de_ok[(sizeof(struct de) == 280) ? 1 : -1];

static void copyname(char *d, const char *s)
{
    int i;

    for (i = 0; i < 255 && s[i]; i++)
        d[i] = s[i];
    d[i] = 0;
}

static int keep(const void *p)
{
    const struct de *e = p;

    return e->name[0] != 0;
}

static int cmp(const void *a, const void *b)
{
    const struct de *da = *(const struct de *const *)a;
    const struct de *db = *(const struct de *const *)b;

    return strcmp(da->name, db->name);
}

/* Directory reads, including a sorted scandir of the root. */
int main(void)
{
    void *(*od)(const char *);
    int (*sc)(const char *, void *, void *, void *);
    void *dir;
    void **list;
    struct de *e;
    struct de ent;
    struct de *res;
    char first[256];
    char second[256];
    long loc;
    int fd;
    int n;
    int i;
    int sawdot;
    int sawdd;

    od = opendir;
    dir = od("/");
    if (!dir)
        return 1;
    e = readdir(dir);
    if (!e || !e->name[0])
        return 2;
    copyname(first, e->name);
    loc = telldir(dir);
    e = readdir(dir);
    if (!e || !e->name[0])
        return 3;
    copyname(second, e->name);
    seekdir(dir, loc);
    e = readdir(dir);
    if (!e || strcmp(e->name, second) != 0)
        return 4;
    rewinddir(dir);
    e = readdir(dir);
    if (!e || strcmp(e->name, first) != 0)
        return 5;
    if (closedir(dir) != 0)
        return 6;

    dir = opendir("/");
    if (!dir)
        return 7;
    res = (struct de *)1;
    if (readdir_r(dir, &ent, (void **)&res) != 0 || res != &ent || !ent.name[0])
        return 8;
    if (closedir(dir) != 0)
        return 9;

    fd = open("/", 0x10000, 0);
    if (fd < 0)
        return 10;
    dir = fdopendir(fd);
    if (!dir)
        return 11;
    e = readdir(dir);
    if (!e || !e->name[0])
        return 12;
    if (closedir(dir) != 0)
        return 13;

    errno = 7;
    if (opendir("/tmp/filtcc-no-such-px") || errno != 2)
        return 14;
    list = 0;
    errno = 7;
    if (scandir("/tmp/filtcc-no-such-px", &list, 0, 0) != -1 || errno != 2)
        return 15;

    sc = scandir;
    list = 0;
    n = sc("/", &list, keep, cmp);
    if (n < 2 || !list)
        return 16;
    sawdot = 0;
    sawdd = 0;
    for (i = 0; i < n; i++) {
        e = list[i];
        if (!e)
            return 17;
        if (i > 0 && strcmp(((struct de *)list[i - 1])->name, e->name) > 0)
            return 18;
        if (strcmp(e->name, ".") == 0)
            sawdot = 1;
        if (strcmp(e->name, "..") == 0)
            sawdd = 1;
    }
    if (!sawdot || !sawdd)
        return 19;
    for (i = 0; i < n; i++)
        free(list[i]);
    free(list);
    if (write(1, "ok\n", 3) != 3)
        return 20;
    return 0;
}
