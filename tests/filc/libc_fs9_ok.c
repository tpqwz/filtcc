#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <stdlib.h>
#include <unistd.h>

int mkostemp(char *, int);
int mkostemps(char *, int, int);

static void set(char *d, const char *s)
{
    while (*s)
        *d++ = *s++;
    *d = 0;
}

static int same(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

static int alnum(char c)
{
    if (c >= 'a' && c <= 'z')
        return 1;
    if (c >= 'A' && c <= 'Z')
        return 1;
    if (c >= '0' && c <= '9')
        return 1;
    return 0;
}

/* Six letters or digits, and not the original XXXXXX. */
static int replaced(const char *s)
{
    int i, x;

    x = 1;
    for (i = 0; i < 6; i++) {
        if (!alnum(s[i]))
            return 0;
        if (s[i] != 'X')
            x = 0;
    }
    return !x;
}

/* Unique files and one directory from a template ending in XXXXXX. */
int main(void)
{
    struct stat st;
    char a[16], b[16], c[16], d[16], e[16], f[16], g[16], h[16];
    char buf[4];
    int fd, fd2, n;
    int (*mk)(char *);
    int (*ms)(char *, int);
    int (*mo)(char *, int);
    int (*mos)(char *, int, int);
    char *(*md)(char *);
    char *p;

    if (chdir("/tmp") != 0)
        return 2;
    rmdir("filtcc-fs9");
    if (mkdir("filtcc-fs9", 0700) != 0)
        return 3;
    if (chdir("filtcc-fs9") != 0)
        return 4;

    set(a, "fXXXXXX");
    mk = mkstemp;
    fd = mk(a);
    if (fd < 0)
        return 5;
    if (a[0] != 'f' || !replaced(a + 1) || a[7] != 0)
        return 6;
    if (fstat(fd, &st) != 0 || (st.st_mode & 0777) != 0600 || st.st_size != 0)
        return 7;
    if (write(fd, "xy", 2) != 2)
        return 8;

    set(b, "fXXXXXX");
    fd2 = mkstemp(b);
    if (fd2 < 0 || same(a, b) || b[0] != 'f' || !replaced(b + 1))
        return 9;
    if (close(fd) != 0 || close(fd2) != 0 || unlink(a) != 0 || unlink(b) != 0)
        return 10;

    set(c, "pXXXXXX.suf");
    ms = mkstemps;
    fd = ms(c, 4);
    if (fd < 0 || c[0] != 'p' || !replaced(c + 1))
        return 11;
    if (c[7] != '.' || c[8] != 's' || c[9] != 'u' || c[10] != 'f' || c[11] != 0)
        return 12;
    if (fstat(fd, &st) != 0 || (st.st_mode & 0777) != 0600)
        return 13;
    if (close(fd) != 0 || unlink(c) != 0)
        return 14;

    set(d, "oXXXXXX");
    mo = mkostemp;
    fd = mo(d, O_APPEND);
    if (fd < 0 || d[0] != 'o' || !replaced(d + 1))
        return 15;
    if (write(fd, "xy", 2) != 2 || lseek(fd, 0, 0) != 0 || write(fd, "Z", 1) != 1)
        return 16;
    if (lseek(fd, 0, 0) != 0 || read(fd, buf, 3) != 3)
        return 17;
    if (buf[0] != 'x' || buf[1] != 'y' || buf[2] != 'Z')
        return 18;
    if (close(fd) != 0 || unlink(d) != 0)
        return 19;

    set(e, "cXXXXXX");
    fd = mkostemp(e, O_CLOEXEC);
    if (fd < 0 || e[0] != 'c' || !replaced(e + 1))
        return 20;
    if (close(fd) != 0 || unlink(e) != 0)
        return 21;

    set(f, "gXXXXXX");
    errno = 7;
    if (mkostemp(f, 0x400000) != -1 || errno != 22 || !same(f, "gXXXXXX"))
        return 22;

    set(g, "nope");
    errno = 7;
    if (mkstemp(g) != -1 || errno != 22 || !same(g, "nope"))
        return 23;
    set(g, "XXXXX");
    errno = 7;
    if (mkstemp(g) != -1 || errno != 22 || !same(g, "XXXXX"))
        return 24;
    set(g, "XXXXXXab");
    errno = 7;
    if (mkstemps(g, 1) != -1 || errno != 22 || !same(g, "XXXXXXab"))
        return 25;
    set(g, "XXXXXX");
    errno = 7;
    if (mkstemps(g, -1) != -1 || errno != 22 || !same(g, "XXXXXX"))
        return 26;
    errno = 7;
    if (mkstemps(g, 7) != -1 || errno != 22 || !same(g, "XXXXXX"))
        return 27;

    set(g, "XXXXXXab");
    fd = mkstemps(g, 2);
    if (fd < 0 || !replaced(g) || g[6] != 'a' || g[7] != 'b' || g[8] != 0)
        return 28;
    if (close(fd) != 0 || unlink(g) != 0)
        return 29;

    set(h, "sXXXXXX.z");
    mos = mkostemps;
    fd = mos(h, 2, 0);
    if (fd < 0 || h[0] != 's' || !replaced(h + 1) || h[7] != '.' || h[8] != 'z')
        return 30;
    if (close(fd) != 0 || unlink(h) != 0)
        return 31;

    set(a, "dXXXXXX");
    md = mkdtemp;
    p = md(a);
    if (p != a || a[0] != 'd' || !replaced(a + 1))
        return 32;
    if (stat(a, &st) != 0 || !S_ISDIR(st.st_mode) || (st.st_mode & 0777) != 0700)
        return 33;
    if (rmdir(a) != 0)
        return 34;

    set(a, "noXXXXX");
    errno = 7;
    if (mkdtemp(a) != 0 || errno != 22 || !same(a, "noXXXXX"))
        return 35;

    if (chdir("/tmp") != 0 || rmdir("filtcc-fs9") != 0)
        return 36;
    n = (int)write(1, "ok\n", 3);
    if (n != 3)
        return 37;
    return 0;
}
