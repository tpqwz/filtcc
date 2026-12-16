#include <errno.h>
#include <sys/random.h>
#include <unistd.h>

static void fill(unsigned char *p, int n)
{
    int i;

    for (i = 0; i < n; i++)
        p[i] = 0x5a;
}

static int changed(const unsigned char *p, int n)
{
    int i;

    for (i = 0; i < n; i++)
        if (p[i] != 0x5a)
            return 1;
    return 0;
}

/* Random bytes come from the kernel. More than 256 is refused. */
int main(void)
{
    unsigned char b[16];
    unsigned char z[4];
    ssize_t n;
    ssize_t (*gr)(void *, size_t, unsigned int);
    int (*ge)(void *, size_t);
    int i;

    fill(b, 16);
    errno = 7;
    n = getrandom(b, 16, 0);
    if (n != 16 || errno != 7 || !changed(b, 16))
        return 2;
    gr = getrandom;
    fill(b, 16);
    errno = 7;
    n = gr(b, 4, 1);
    if (n != 4 || errno != 7 || !changed(b, 4))
        return 3;
    for (i = 4; i < 16; i++)
        if (b[i] != 0x5a)
            return 4;
    fill(z, 4);
    errno = 7;
    if (getrandom(z, 0, 0) != 0 || errno != 7 || z[0] != 0x5a)
        return 5;
    errno = 7;
    if (getrandom(0, 0, 0) != 0 || errno != 7)
        return 6;
    errno = 7;
    if (getrandom((void *)1, 0, 0) != 0 || errno != 7)
        return 7;
    errno = 7;
    if (getrandom(b, 16, 8) != -1 || errno != 22)
        return 8;

    fill(b, 16);
    errno = 7;
    if (getentropy(b, 16) != 0 || errno != 7 || !changed(b, 16))
        return 9;
    ge = getentropy;
    fill(b, 16);
    errno = 7;
    if (ge(b, 8) != 0 || errno != 7 || !changed(b, 8))
        return 10;
    for (i = 8; i < 16; i++)
        if (b[i] != 0x5a)
            return 11;
    fill(z, 4);
    errno = 7;
    if (getentropy(z, 0) != 0 || errno != 7 || z[0] != 0x5a)
        return 12;
    errno = 7;
    if (getentropy(0, 0) != 0 || errno != 7)
        return 13;
    fill(z, 4);
    errno = 7;
    if (getentropy(z, 257) != -1 || errno != 5 || z[0] != 0x5a)
        return 14;
    errno = 7;
    if (getentropy(0, 257) != -1 || errno != 5)
        return 15;
    if (write(1, "ok\n", 3) != 3)
        return 16;
    return 0;
}
