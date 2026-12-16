#include <stdio.h>
#include <unistd.h>

int open(const char *path, int flags, unsigned mode);

int main(void)
{
    const char *path = "/tmp/filtcc-stdio-asprintf";
    char *s;
    char buf[8];
    FILE *fp;
    int fd;
    int (*ap)(char **, const char *, ...);
    int (*dp)(int, const char *, ...);

    s = 0;
    if (asprintf(&s, "%d", 42) != 2 || !s || s[0] != '4' || s[1] != '2' || s[2] != 0)
        return 2;
    ap = asprintf;
    if (ap(&s, "%s", "hi") != 2 || s[0] != 'h' || s[1] != 'i' || s[2] != 0)
        return 3;
    fd = open(path, 1 | 64 | 512, 0644);
    if (fd < 0)
        return 4;
    if (dprintf(fd, "%d", 7) != 1)
        return 5;
    dp = dprintf;
    if (dp(fd, "%s", "xy") != 2)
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
