#include <errno.h>
#include <unistd.h>

struct ld {
    unsigned long long mant;
    unsigned exp;
};

extern long double strtold_l(const char *, char **, void *);

static struct ld bits(long double x)
{
    union { long double x; unsigned char b[16]; } u;
    struct ld r;
    int i;

    u.x = x;
    r.mant = 0;
    r.exp = 0;
    for (i = 0; i < 8; i++)
        r.mant |= (unsigned long long)u.b[i] << (8 * i);
    r.exp = (unsigned)u.b[8] | ((unsigned)u.b[9] << 8);
    return r;
}

static int one(const char *s, void *loc, unsigned long long mant, unsigned exp,
    int err, int off)
{
    char *end = (char *)1;
    struct ld b;
    long double v;

    errno = 7;
    v = strtold_l(s, &end, loc);
    b = bits(v);
    if (b.mant != mant || b.exp != exp || errno != err)
        return 0;
    if (end != s + off)
        return 0;
    return 1;
}

int main(void)
{
    char buf[] = "42abc";
    char *end = (char *)1;
    struct ld b;
    long double v;
    void *bad = (void *)1;
    void *global = (void *)-1;

    errno = 7;
    v = strtold_l(buf, &end, bad);
    b = bits(v);
    if (b.mant != 0xa800000000000000ULL || b.exp != 0x4004 || errno != 7
        || end != buf + 2 || end[0] != 'a' || end[-1] != '2')
        return 2;
    errno = 7;
    v = strtold_l("42", 0, global);
    b = bits(v);
    if (b.mant != 0xa800000000000000ULL || b.exp != 0x4004 || errno != 7)
        return 3;
    if (!one("0x0.ffffffffffffffffp-16382", bad, 0x8000000000000000ULL,
            0x0001, 34, 27))
        return 4;
    if (!one("0x1p-16382", global, 0x8000000000000000ULL, 0x0001, 7, 10))
        return 5;
    if (!one("1e4932", bad, 0xd72cb2a95c7ef6cdULL, 0x7ffe, 7, 6))
        return 6;
    if (!one("0x1.0000000000000001p-16382", global, 0x8000000000000000ULL,
            0x0001, 7, 27))
        return 7;
    if (write(1, "ok\n", 3) != 3)
        return 8;
    return 0;
}
