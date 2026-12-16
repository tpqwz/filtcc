#include <errno.h>

void qsort_r(void *, unsigned long, unsigned long,
    int (*)(const void *, const void *, void *), void *);
int alphasort(const void *, const void *);
int versionsort(const void *, const void *);
int scandir(const char *, void *, void *, void *);
int scandirat(int, const char *, void *, void *, void *);
long sysconf(int);
long pathconf(const char *, int);
long fpathconf(int, int);
int getpagesize(void);
int getrlimit(int, unsigned long *);
int getpid(void);
int mkdir(const char *, unsigned);
int open(const char *, int, unsigned);
int close(int);
int pipe(int *);
int unlink(const char *);
int rmdir(const char *);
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

static int cmp_dir(const void *a, const void *b, void *arg)
{
    int x = *(const int *)a;
    int y = *(const int *)b;
    int dir = *(int *)arg;

    if (dir < 0)
        return y - x;
    return x - y;
}

static void setname(struct de *d, const char *s)
{
    int i;

    for (i = 0; i < 256; i++)
        d->name[i] = 0;
    for (i = 0; s[i]; i++)
        d->name[i] = s[i];
}

static void copyto(char *d, const char *s)
{
    int i = 0;

    while (s[i]) {
        d[i] = s[i];
        i++;
    }
    d[i] = 0;
}

static void join(char *d, const char *dir, const char *name)
{
    int i = 0;
    int j = 0;

    while (dir[i]) {
        d[i] = dir[i];
        i++;
    }
    d[i++] = '/';
    while (name[j])
        d[i++] = name[j++];
    d[i] = 0;
}

static void pidleaf(char *d)
{
    int pid = getpid();
    int n = 0;
    int i;
    char tmp[16];
    char prefix[12];

    copyto(prefix, "filtcc-qs-");
    copyto(d, prefix);
    i = 0;
    while (d[i])
        i++;
    if (!pid)
        tmp[n++] = '0';
    while (pid) {
        tmp[n++] = (char)('0' + pid % 10);
        pid /= 10;
    }
    while (n)
        d[i++] = tmp[--n];
    d[i] = 0;
}

static int isname(void *e, const char *s)
{
    char *n = (char *)e + 19;
    int i = 0;

    while (s[i]) {
        if (n[i] != s[i])
            return 0;
        i++;
    }
    return n[i] == 0;
}

static int order5(void **list, int n, const char *a, const char *b,
    const char *c, const char *d, const char *e)
{
    if (n != 5 || !list)
        return 0;
    if (!isname(list[0], a) || !isname(list[1], b) || !isname(list[2], c))
        return 0;
    if (!isname(list[3], d) || !isname(list[4], e))
        return 0;
    return 1;
}

static void freelist(void **list, int n)
{
    int i;

    for (i = 0; i < n; i++)
        free(list[i]);
    free(list);
}

static int mkfile(const char *path)
{
    int fd = open(path, 0x241, 420);

    if (fd < 0)
        return -1;
    if (close(fd) < 0)
        return -1;
    return 0;
}

/* A thunked sort, directory order, and conf values from the kernel. */
int main(void)
{
    void (*qr)(void *, unsigned long, unsigned long,
        int (*)(const void *, const void *, void *), void *);
    int (*as)(const void *, const void *);
    int (*vs)(const void *, const void *);
    int (*sr)(int, const char *, void *, void *, void *);
    long (*sy)(int);
    long (*pc)(const char *, int);
    int v[8];
    int dir;
    int i;
    struct de da;
    struct de db;
    void *pa;
    void *pb;
    unsigned long rl[2];
    long arg;
    long pages;
    long name_max;
    long got;
    char leaf[32];
    char path[64];
    char file[80];
    void **list;
    int n;
    int fd;
    int fds[2];
    int err;

    qr = qsort_r;
    v[0] = 5;
    v[1] = 1;
    v[2] = 8;
    v[3] = 3;
    v[4] = 7;
    v[5] = 2;
    v[6] = 6;
    v[7] = 4;
    dir = 1;
    qr(v, 8, sizeof(int), cmp_dir, &dir);
    for (i = 0; i < 8; i++)
        if (v[i] != i + 1)
            return 1;
    dir = -1;
    qsort_r(v, 8, sizeof(int), cmp_dir, &dir);
    for (i = 0; i < 8; i++)
        if (v[i] != 8 - i)
            return 2;
    qr(0, 0, 4, 0, 0);

    setname(&da, "a2");
    setname(&db, "a10");
    pa = &da;
    pb = &db;
    as = alphasort;
    vs = versionsort;
    if (as(&pa, &pb) <= 0 || vs(&pa, &pb) >= 0)
        return 3;
    setname(&db, "a2");
    if (alphasort(&pa, &pb) != 0 || versionsort(&pa, &pb) != 0)
        return 4;
    setname(&da, "b");
    setname(&db, "a");
    if (alphasort(&pa, &pb) <= 0)
        return 5;

    errno = 7;
    sy = sysconf;
    pages = getpagesize();
    if (pages < 4096 || (pages & (pages - 1)) || sy(30) != pages)
        return 6;
    if (sysconf(2) != 100 || sysconf(7) != 1 || sysconf(29) != 200809L)
        return 7;
    if (sysconf(87) != 32 || sysconf(101) != 8 || sysconf(109) != 20)
        return 8;
    if (sysconf(104) != 2147483647L || errno != 7)
        return 9;
    if (getrlimit(7, rl) != 0)
        return 10;
    got = sysconf(4);
    if (rl[0] > 9223372036854775807ul) {
        if (got != 9223372036854775807L)
            return 11;
    } else if (got != (long)rl[0] || got <= 2) {
        return 11;
    }
    if (getrlimit(3, rl) != 0)
        return 12;
    arg = 131072;
    if (rl[0] != ~(unsigned long)0 && rl[0] / 4 > 131072ul)
        arg = (long)(rl[0] / 4);
    if (sysconf(0) != arg)
        return 13;
    if (getrlimit(6, rl) != 0)
        return 14;
    got = sysconf(1);
    if (rl[0] <= 9223372036854775807ul && got != (long)rl[0])
        return 15;
    if (sysconf(84) < 1 || sysconf(83) < sysconf(84))
        return 16;
    got = sysconf(85);
    if (got <= 0 || sysconf(86) <= 0 || sysconf(86) > got || errno != 7)
        return 17;
    errno = 7;
    if (sysconf(-1) != -1 || errno != 22)
        return 18;
    errno = 7;
    if (sy(9999) != -1 || errno != 22)
        return 19;

    errno = 7;
    pc = pathconf;
    name_max = pc("/tmp", 3);
    if (name_max <= 0 || pathconf("/tmp", 4) != 4096)
        return 20;
    if (pathconf("/tmp", 5) != 4096 || pathconf("/tmp", 6) != 1)
        return 21;
    if (pathconf("/tmp", 7) != 1 || pathconf("/tmp", 13) != 64)
        return 22;
    if (pathconf("/tmp", 20) != 1 || pathconf("/tmp", 17) <= 0)
        return 23;
    if (pathconf("/tmp", 18) != pathconf("/tmp", 17) || errno != 7)
        return 24;
    fd = open("/tmp", 0, 0);
    if (fd < 0)
        return 25;
    if (fpathconf(fd, 3) != name_max || fpathconf(fd, 4) != 4096)
        return 26;
    if (close(fd) < 0)
        return 27;
    errno = 7;
    if (pathconf("/tmp/filtcc-no-such-qs", 3) != -1 || errno != 2)
        return 28;
    errno = 7;
    if (fpathconf(-1, 3) != -1 || errno != 9)
        return 29;
    errno = 7;
    if (pathconf("/tmp", 99) != -1 || errno != 22)
        return 30;
    if (pipe(fds) != 0)
        return 31;
    errno = 7;
    if (fpathconf(fds[0], 5) != 4096 || errno != 7)
        return 32;
    if (close(fds[0]) < 0 || close(fds[1]) < 0)
        return 33;

    pidleaf(leaf);
    join(path, "/tmp", leaf);
    if (mkdir(path, 493) != 0)
        return 34;
    join(file, path, "a10");
    if (mkfile(file) != 0)
        return 35;
    join(file, path, "a2");
    if (mkfile(file) != 0)
        return 36;
    join(file, path, "b");
    if (mkfile(file) != 0)
        return 37;
    list = 0;
    n = scandir(path, &list, 0, alphasort);
    if (!order5(list, n, ".", "..", "a10", "a2", "b"))
        return 38;
    freelist(list, n);
    list = 0;
    n = scandir(path, &list, 0, versionsort);
    if (!order5(list, n, ".", "..", "a2", "a10", "b"))
        return 39;
    freelist(list, n);
    list = 0;
    n = scandirat(-100, path, &list, 0, alphasort);
    if (!order5(list, n, ".", "..", "a10", "a2", "b"))
        return 40;
    freelist(list, n);
    fd = open("/tmp", 0x10000, 0);
    if (fd < 0)
        return 41;
    list = 0;
    sr = scandirat;
    n = sr(fd, leaf, &list, 0, versionsort);
    if (!order5(list, n, ".", "..", "a2", "a10", "b"))
        return 42;
    freelist(list, n);
    if (close(fd) < 0)
        return 43;
    errno = 7;
    list = 0;
    if (scandirat(-1, leaf, &list, 0, 0) != -1 || errno != 9)
        return 44;

    join(file, path, "a10");
    unlink(file);
    join(file, path, "a2");
    unlink(file);
    join(file, path, "b");
    unlink(file);
    if (rmdir(path) != 0)
        return 45;
    err = write(1, "ok\n", 3);
    if (err != 3)
        return 46;
    return 0;
}
