#include <stdarg.h>
#include <stdio.h>
#include <unistd.h>

int open(const char *path, int flags, unsigned mode);

static int call_as(char **s, const char *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = vasprintf(s, fmt, ap);
    va_end(ap);
    return r;
}

static int call_as_p(char **s, const char *fmt, ...)
{
    va_list ap;
    int (*fn)(char **, const char *, va_list);
    int r;

    fn = vasprintf;
    va_start(ap, fmt);
    r = fn(s, fmt, ap);
    va_end(ap);
    return r;
}

static int call_vd(int fd, const char *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = vdprintf(fd, fmt, ap);
    va_end(ap);
    return r;
}

static int call_vd_p(int fd, const char *fmt, ...)
{
    va_list ap;
    int (*fn)(int, const char *, va_list);
    int r;

    fn = vdprintf;
    va_start(ap, fmt);
    r = fn(fd, fmt, ap);
    va_end(ap);
    return r;
}

int main(void)
{
    const char *path = "/tmp/filtcc-stdio-vasprintf";
    char *s;
    char buf[8];
    FILE *fp;
    int fd;

    s = 0;
    if (call_as(&s, "%d", 42) != 2 || !s || s[0] != '4' || s[1] != '2' || s[2] != 0)
        return 2;
    if (call_as_p(&s, "%s", "hi") != 2 || s[0] != 'h' || s[1] != 'i' || s[2] != 0)
        return 3;
    fd = open(path, 1 | 64 | 512, 0644);
    if (fd < 0)
        return 4;
    if (call_vd(fd, "%d", 7) != 1)
        return 5;
    if (call_vd_p(fd, "%s", "xy") != 2)
        return 6;
    if (close(fd) != 0)
        return 7;
    fp = fopen(path, "r");
    if (!fp || fread(buf, 1, 8, fp) != 3 || buf[0] != '7' || buf[1] != 'x'
        || buf[2] != 'y')
        return 8;
    fclose(fp);
    remove(path);
    if (write(1, "ok\n", 3) != 3)
        return 9;
    return 0;
}
