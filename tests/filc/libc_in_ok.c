#include <errno.h>

/* inet_pton parses. inet_ntop prints the canonical text. */

int inet_pton(int, const char *, void *);
const char *inet_ntop(int, const void *, char *, unsigned);
long write(int, const void *, unsigned long);

static int eq(const char *a, const char *b)
{
    int i = 0;

    if (!a || !b)
        return 0;
    while (a[i] && a[i] == b[i])
        i++;
    return a[i] == b[i];
}

static int round6(int (*pt)(int, const char *, void *),
    const char *(*nt)(int, const void *, char *, unsigned),
    const char *text, const char *canon)
{
    unsigned char b[16];
    char out[64];
    int i;
    const char *s;

    for (i = 0; i < 16; i++)
        b[i] = 0xab;
    errno = 7;
    if (pt(10, text, b) != 1 || errno != 7)
        return 0;
    errno = 7;
    s = nt(10, b, out, 64);
    if (s != out || errno != 7 || !eq(s, canon))
        return 0;
    return 1;
}

int main(void)
{
    int (*pt)(int, const char *, void *);
    const char *(*nt)(int, const void *, char *, unsigned);
    unsigned char b[16];
    unsigned char ip[4];
    char out[64];
    const char *s;
    int i;

    pt = inet_pton;
    nt = inet_ntop;

    for (i = 0; i < 4; i++)
        b[i] = 0xab;
    errno = 7;
    if (pt(2, "1.2.3.4", b) != 1 || errno != 7)
        return 1;
    if (b[0] != 1 || b[1] != 2 || b[2] != 3 || b[3] != 4)
        return 2;
    errno = 7;
    s = nt(2, b, out, 16);
    if (s != out || errno != 7 || !eq(s, "1.2.3.4"))
        return 3;

    errno = 7;
    if (pt(2, "0.0.0.0", b) != 1 || errno != 7)
        return 4;
    if (b[0] || b[1] || b[2] || b[3])
        return 5;
    errno = 7;
    if (pt(2, "255.255.255.255", b) != 1 || errno != 7)
        return 6;
    if (b[0] != 255 || b[1] != 255 || b[2] != 255 || b[3] != 255)
        return 7;
    s = nt(2, b, out, 16);
    if (!eq(s, "255.255.255.255"))
        return 8;

    for (i = 0; i < 4; i++)
        b[i] = 0xab;
    errno = 7;
    if (pt(2, "01.2.3.4", b) != 0 || errno != 7 || b[0] != 0xab)
        return 9;
    errno = 7;
    if (pt(2, "1.2.3", b) != 0 || errno != 7)
        return 10;
    errno = 7;
    if (pt(2, "1.2.3.256", b) != 0 || errno != 7)
        return 11;
    errno = 7;
    if (pt(2, "1.2.3.4a", b) != 0 || errno != 7)
        return 12;
    errno = 7;
    if (pt(99, "1.2.3.4", b) != -1 || errno != 97 || b[0] != 0xab)
        return 13;

    if (!round6(pt, nt, "::", "::"))
        return 20;
    if (!round6(pt, nt, "::1", "::1"))
        return 21;
    if (!round6(pt, nt, "1::", "1::"))
        return 22;
    if (!round6(pt, nt, "2001:DB8::1", "2001:db8::1"))
        return 23;
    if (!round6(pt, nt, "::ffff:192.0.2.1", "::ffff:192.0.2.1"))
        return 24;
    if (!round6(pt, nt, "1:0:0:0:2:0:0:3", "1::2:0:0:3"))
        return 25;
    if (!round6(pt, nt, "1:0:0:2:0:0:0:3", "1:0:0:2::3"))
        return 26;
    if (!round6(pt, nt, "1:2:3:4:5:6:7:0", "1:2:3:4:5:6:7:0"))
        return 27;
    if (!round6(pt, nt, "::1.2.3.4", "::1.2.3.4"))
        return 28;
    if (!round6(pt, nt, "::ffff:0:1", "::ffff:0.0.0.1"))
        return 29;
    if (!round6(pt, nt, "0:0:0:0:0:0:0:0", "::"))
        return 30;

    for (i = 0; i < 16; i++)
        b[i] = 0xab;
    errno = 7;
    if (pt(10, "1::2::3", b) != 0 || errno != 7 || b[0] != 0xab)
        return 31;
    errno = 7;
    if (pt(10, "fe80::1%lo", b) != 0 || errno != 7)
        return 32;
    errno = 7;
    if (pt(10, "1:2:3:4:5:6:7", b) != 0 || errno != 7)
        return 33;

    ip[0] = 1;
    ip[1] = 2;
    ip[2] = 3;
    ip[3] = 4;
    errno = 7;
    out[0] = 'Z';
    s = nt(2, ip, out, 8);
    if (s != out || errno != 7 || !eq(s, "1.2.3.4"))
        return 40;
    errno = 7;
    out[0] = 'Z';
    s = nt(2, ip, out, 7);
    if (s || errno != 28 || out[0] != 'Z')
        return 41;
    errno = 7;
    out[0] = 'Z';
    s = nt(2, ip, out, 0);
    if (s || errno != 28 || out[0] != 'Z')
        return 42;
    errno = 7;
    out[0] = 'Z';
    s = nt(99, ip, out, 16);
    if (s || errno != 97 || out[0] != 'Z')
        return 43;

    if (write(1, "ok\n", 3) != 3)
        return 44;
    return 0;
}
