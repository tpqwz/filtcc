#include <errno.h>
#include <string.h>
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

/* Known errors that fit return 0. A short buffer keeps a NUL. Unknown is 22. */
int main(void)
{
    unsigned char buf[64];
    unsigned char tiny[8];
    unsigned char one;
    int (*fn)(int, char *, size_t);
    int r;

    fill(buf, 64);
    errno = 7;
    r = strerror_r(0, (char *)buf, 64);
    if (r != 0 || errno != 7 || !same((char *)buf, "Success") || buf[8] != 0x5a)
        return 2;
    fill(buf, 64);
    errno = 7;
    r = strerror_r(ENOENT, (char *)buf, 64);
    if (r != 0 || errno != 7 || !same((char *)buf, "No such file or directory")
        || buf[26] != 0x5a)
        return 3;
    fill(tiny, 8);
    errno = 7;
    r = strerror_r(ENOENT, (char *)tiny, 4);
    if (r != ERANGE || errno != 7 || tiny[0] != 'N' || tiny[1] != 'o'
        || tiny[2] != ' ' || tiny[3] != 0 || tiny[4] != 0x5a)
        return 4;
    fill(tiny, 8);
    errno = 7;
    r = strerror_r(0, (char *)tiny, 1);
    if (r != ERANGE || errno != 7 || tiny[0] != 0 || tiny[1] != 0x5a)
        return 5;
    fill(tiny, 8);
    errno = 7;
    r = strerror_r(0, (char *)tiny, 7);
    if (r != ERANGE || errno != 7 || !same((char *)tiny, "Succes")
        || tiny[7] != 0x5a)
        return 6;
    one = 0x5a;
    errno = 7;
    r = strerror_r(ENOENT, (char *)&one, 0);
    if (r != ERANGE || errno != 7 || one != 0x5a)
        return 7;
    errno = 7;
    r = strerror_r(ENOENT, 0, 0);
    if (r != ERANGE || errno != 7)
        return 8;
    fill(buf, 64);
    errno = 7;
    r = strerror_r(99999, (char *)buf, 64);
    if (r != EINVAL || errno != 7 || !same((char *)buf, "Unknown error 99999"))
        return 9;
    fill(tiny, 8);
    errno = 7;
    r = strerror_r(99999, (char *)tiny, 4);
    if (r != EINVAL || errno != 7 || tiny[0] != 'U' || tiny[1] != 'n'
        || tiny[2] != 'k' || tiny[3] != 0 || tiny[4] != 0x5a)
        return 10;
    errno = 7;
    r = strerror_r(99999, 0, 0);
    if (r != EINVAL || errno != 7)
        return 11;
    fill(buf, 64);
    errno = 7;
    r = strerror_r(-1, (char *)buf, 64);
    if (r != EINVAL || errno != 7 || !same((char *)buf, "Unknown error -1"))
        return 12;
    fn = strerror_r;
    fill(buf, 64);
    errno = 7;
    r = fn(0, (char *)buf, 64);
    if (r != 0 || errno != 7 || !same((char *)buf, "Success"))
        return 13;
    if (write(1, "ok\n", 3) != 3)
        return 14;
    return 0;
}
