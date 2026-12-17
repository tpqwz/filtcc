#include <errno.h>

/* inet_aton takes one to four parts. inet_ntoa prints a static text.
 * inet_addr returns the same bits, or all-ones when the text is bad. */

int inet_aton(const char *, void *);
unsigned inet_addr(const char *);
struct in_addr { unsigned s_addr; };
char *inet_ntoa(struct in_addr);
long write(int, const void *, unsigned long);

static int eq(const char *a, const char *b)
{
    int i = 0;

    while (a[i] && a[i] == b[i])
        i++;
    return a[i] == b[i];
}

static int is4(const unsigned char *b, int a, int c, int d, int e)
{
    return b[0] == a && b[1] == c && b[2] == d && b[3] == e;
}

static int good(const char *s, unsigned char *b, int a, int c, int d, int e)
{
    int i;

    for (i = 0; i < 4; i++)
        b[i] = 0xab;
    errno = 7;
    if (inet_aton(s, b) != 1 || errno != 7)
        return 0;
    return is4(b, a, c, d, e);
}

static int bad(const char *s, unsigned char *b)
{
    int i;

    for (i = 0; i < 4; i++)
        b[i] = 0xab;
    errno = 7;
    if (inet_aton(s, b) != 0 || errno != 7)
        return 0;
    return b[0] == 0xab && b[1] == 0xab && b[2] == 0xab && b[3] == 0xab;
}

static void copy(char *d, const char *s)
{
    int i = 0;

    while (s[i]) {
        d[i] = s[i];
        i++;
    }
    d[i] = 0;
}

int main(void)
{
    unsigned char b[4];
    struct in_addr a;
    char *s;
    char *again;
    char saved[16];
    int i;

    if (!good("1.2.3.4", b, 1, 2, 3, 4))
        return 1;
    if (!good("1.2.3", b, 1, 2, 0, 3))
        return 2;
    if (!good("1.2", b, 1, 0, 0, 2))
        return 3;
    if (!good("1", b, 0, 0, 0, 1))
        return 4;
    if (!good("0x7f000001", b, 127, 0, 0, 1))
        return 5;
    if (!good("0177.0.0.1", b, 127, 0, 0, 1))
        return 6;
    if (!good("0x1.0x2.0x3.0x4", b, 1, 2, 3, 4))
        return 7;
    if (!good("1.2.3.010", b, 1, 2, 3, 8))
        return 8;
    if (!good("1.2.65535", b, 1, 2, 255, 255))
        return 9;
    if (!good("1.16777215", b, 1, 255, 255, 255))
        return 10;
    if (!good("4294967295", b, 255, 255, 255, 255))
        return 11;
    if (!good("256", b, 0, 0, 1, 0))
        return 12;
    if (!good("1.2.3.4 ", b, 1, 2, 3, 4))
        return 13;
    if (!good("1 foo", b, 0, 0, 0, 1))
        return 14;
    if (!good("1 .2", b, 0, 0, 0, 1))
        return 15;
    if (!bad("1.2.3.4a", b) || !bad("08", b) || !bad(" 1.2.3.4", b))
        return 16;
    if (!bad("1.16777216", b) || !bad("", b) || !bad("1.2.3.256", b))
        return 17;

    errno = 7;
    if (inet_aton("8.8.8.8", 0) != 1 || errno != 7)
        return 18;

    errno = 7;
    if (inet_addr("1.2.3.4") != 0x04030201u || errno != 7)
        return 19;
    errno = 7;
    if (inet_addr("nope") != 0xffffffffu || errno != 7)
        return 20;
    errno = 7;
    if (inet_addr("255.255.255.255") != 0xffffffffu || errno != 7)
        return 21;
    errno = 7;
    if (inet_addr("1.2.3") != 0x03000201u || errno != 7)
        return 22;

    a.s_addr = 0x04030201u;
    errno = 7;
    s = inet_ntoa(a);
    if (!s || errno != 7 || !eq(s, "1.2.3.4"))
        return 23;
    copy(saved, s);
    a.s_addr = 0;
    errno = 7;
    again = inet_ntoa(a);
    if (again != s || errno != 7 || !eq(again, "0.0.0.0") || !eq(s, "0.0.0.0"))
        return 24;
    if (!eq(saved, "1.2.3.4"))
        return 25;
    a.s_addr = 0xffffffffu;
    errno = 7;
    s = inet_ntoa(a);
    if (errno != 7 || !eq(s, "255.255.255.255"))
        return 26;
    for (i = 0; s[i]; i++)
        ;
    if (i != 15)
        return 27;

    if (write(1, "ok\n", 3) != 3)
        return 28;
    return 0;
}
