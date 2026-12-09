#include <fcntl.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
int ptsname_r(int fd, char *buf, size_t buflen);
int main(void)
{
    char buf[64];
    int fd, n;
    int (*fn)(int, char *, size_t);
    fd = open("/dev/ptmx", O_RDWR | O_NOCTTY);
    if (fd < 0)
        return 2;
    if (grantpt(fd) != 0 || unlockpt(fd) != 0)
        return 3;
    n = ptsname_r(fd, buf, sizeof buf);
    if (n != 0 || strncmp(buf, "/dev/pts/", 9) != 0)
        return 4;
    buf[0] = 'X';
    if (buf[0] != 'X')
        return 5;
    n = ptsname_r(fd, buf, 0);
    if (n != 34)
        return 6;
    fn = ptsname_r;
    n = fn(fd, buf, sizeof buf);
    if (n != 0 || strncmp(buf, "/dev/pts/", 9) != 0)
        return 7;
    close(fd);
    return 0;
}
