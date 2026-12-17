#include <errno.h>
#include <unistd.h>

static void fill(unsigned char *p, int n)
{
    int i;

    for (i = 0; i < n; i++)
        p[i] = 0x5a;
}

static int same(const char *p, const char *s)
{
    int i;

    for (i = 0; s[i]; i++)
        if (p[i] != s[i])
            return 0;
    return p[i] == 0;
}

/* Configuration strings include the terminating NUL in the length. */
int main(void)
{
    unsigned char buf[64];
    unsigned char mark[8];
    size_t n;
    size_t (*fn)(int, char *, size_t);

    fill(buf, 64);
    errno = 7;
    n = confstr(_CS_PATH, (char *)buf, 64);
    if (n != 14 || errno != 7 || !same((char *)buf, "/bin:/usr/bin")
        || buf[14] != 0x5a)
        return 2;
    errno = 7;
    if (confstr(_CS_PATH, 0, 0) != 14 || errno != 7)
        return 3;
    fill(mark, 8);
    errno = 7;
    if (confstr(_CS_PATH, (char *)mark, 0) != 14 || errno != 7
        || mark[0] != 0x5a)
        return 4;
    fill(mark, 8);
    errno = 7;
    if (confstr(_CS_PATH, (char *)mark, 1) != 14 || errno != 7
        || mark[0] != 0 || mark[1] != 0x5a)
        return 5;
    fill(mark, 8);
    errno = 7;
    if (confstr(_CS_PATH, (char *)mark, 4) != 14 || errno != 7
        || mark[0] != '/' || mark[1] != 'b' || mark[2] != 'i'
        || mark[3] != 0 || mark[4] != 0x5a)
        return 6;
    fn = confstr;
    fill(buf, 64);
    errno = 7;
    if (fn(_CS_V7_WIDTH_RESTRICTED_ENVS, (char *)buf, 64) != 20
        || errno != 7 || !same((char *)buf, "POSIX_V7_LP64_OFF64"))
        return 7;
    fill(buf, 64);
    errno = 7;
    if (fn(_CS_POSIX_V7_LP64_OFF64_CFLAGS, (char *)buf, 64) != 5
        || errno != 7 || !same((char *)buf, "-m64") || buf[5] != 0x5a)
        return 8;
    fill(buf, 64);
    errno = 7;
    if (confstr(_CS_POSIX_V7_ILP32_OFF32_CFLAGS, (char *)buf, 64) != 1
        || errno != 7 || buf[0] != 0 || buf[1] != 0x5a)
        return 9;
    fill(buf, 64);
    errno = 7;
    if (confstr(_CS_GNU_LIBC_VERSION, (char *)buf, 64) != 13
        || errno != 7 || !same((char *)buf, "filtcc 0.3.1"))
        return 10;
    fill(buf, 64);
    errno = 7;
    if (confstr(99999, (char *)buf, 64) != 0 || errno != 22 || buf[0] != 0x5a)
        return 11;
    errno = 7;
    if (confstr(99999, 0, 0) != 0 || errno != 22)
        return 12;
    if (write(1, "ok\n", 3) != 3)
        return 13;
    return 0;
}
