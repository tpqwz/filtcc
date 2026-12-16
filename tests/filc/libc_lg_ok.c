#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

static void fill(unsigned char *p, int n)
{
    int i;

    for (i = 0; i < n; i++)
        p[i] = 0x5a;
}

/* loginuid 4294967295 means this process has no login name. */
static int login_unset(void)
{
    char b[32];
    long n;
    int fd;
    int i;
    unsigned long v;

    fd = open("/proc/self/loginuid", 0, 0);
    if (fd < 0)
        return 0;
    n = read(fd, b, 31);
    close(fd);
    if (n <= 0)
        return 0;
    v = 0;
    for (i = 0; i < n && b[i] >= '0' && b[i] <= '9'; i++)
        v = v * 10 + (unsigned)(b[i] - '0');
    return v == 4294967295ul;
}

int main(void)
{
    unsigned char buf[64];
    int (*fn)(char *, size_t);
    int unset;

    unset = login_unset();
    fill(buf, 64);
    errno = 7;
    if (unset) {
        if (getlogin_r((char *)buf, 64) != 25 || errno != 25 || buf[0] != 0x5a)
            return 2;
        fill(buf, 64);
        errno = 7;
        if (getlogin_r((char *)buf, 0) != 25 || errno != 25 || buf[0] != 0x5a)
            return 3;
        errno = 7;
        if (getlogin_r(0, 0) != 25 || errno != 25)
            return 4;
        fn = getlogin_r;
        fill(buf, 64);
        errno = 7;
        if (fn((char *)buf, 1) != 25 || errno != 25 || buf[0] != 0x5a)
            return 5;
    } else {
        errno = 7;
        if (getlogin_r((char *)buf, 64) != 0 || errno != 7 || buf[0] == 0
            || buf[0] == 0x5a)
            return 2;
        fn = getlogin_r;
        fill(buf, 64);
        if (fn((char *)buf, 64) != 0 || buf[0] == 0)
            return 3;
    }
    if (write(1, "ok\n", 3) != 3)
        return 6;
    return 0;
}
