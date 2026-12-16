#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

int ptsname_r(int fd, char *buf, size_t len);

static void fill(unsigned char *p, int n)
{
    int i;

    for (i = 0; i < n; i++)
        p[i] = 0x5a;
}

static int pts_path(const unsigned char *p)
{
    const char *pre = "/dev/pts/";
    int i;

    for (i = 0; pre[i]; i++)
        if (p[i] != (unsigned char)pre[i])
            return 0;
    if (p[i] < '0' || p[i] > '9')
        return 0;
    while (p[i] >= '0' && p[i] <= '9')
        i++;
    return p[i] == 0;
}

/* The slave path comes from the pty master. A short buffer is left unchanged. */
int main(void)
{
    unsigned char buf[64];
    unsigned char mark[16];
    int fd;
    int devnull;
    int (*fn)(int, char *, size_t);

    fd = open("/dev/ptmx", O_RDWR | O_NOCTTY, 0);
    if (fd < 0)
        return 2;
    fill(buf, 64);
    errno = 7;
    if (ptsname_r(fd, (char *)buf, 64) != 0 || errno != 7 || !pts_path(buf))
        return 3;
    fn = ptsname_r;
    fill(buf, 64);
    errno = 7;
    if (fn(fd, (char *)buf, 64) != 0 || errno != 7 || !pts_path(buf))
        return 4;
    fill(mark, 16);
    errno = 7;
    if (ptsname_r(fd, (char *)mark, 0) != 34 || errno != 34 || mark[0] != 0x5a)
        return 5;
    fill(mark, 16);
    errno = 7;
    if (ptsname_r(fd, (char *)mark, 4) != 34 || errno != 34 || mark[0] != 0x5a)
        return 6;
    errno = 7;
    if (ptsname_r(fd, 0, 0) != 34 || errno != 34)
        return 7;
    fill(mark, 16);
    errno = 7;
    if (ptsname_r(-1, (char *)mark, 0) != 9 || errno != 9 || mark[0] != 0x5a)
        return 8;
    fill(mark, 16);
    errno = 7;
    if (ptsname_r(-1, (char *)mark, 16) != 9 || errno != 9 || mark[0] != 0x5a)
        return 9;
    devnull = open("/dev/null", 0, 0);
    if (devnull < 0)
        return 10;
    fill(mark, 16);
    errno = 7;
    if (ptsname_r(devnull, (char *)mark, 16) != 25 || errno != 25
        || mark[0] != 0x5a)
        return 11;
    close(devnull);
    close(fd);
    if (write(1, "ok\n", 3) != 3)
        return 12;
    return 0;
}
