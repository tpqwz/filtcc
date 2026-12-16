#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

struct ld {
    unsigned long long mant;
    unsigned exp;
};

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

/* ch < 0 skips the character check. off is from the original pointer. */
static int one(const char *s, unsigned long long mant, unsigned exp,
    int err, int off, int ch)
{
    char *end = (char *)1;
    struct ld b;
    long double v;

    errno = 7;
    v = strtold(s, &end);
    b = bits(v);
    if (b.mant != mant || b.exp != exp || errno != err)
        return 0;
    if (end != s + off)
        return 0;
    if (ch >= 0 && (unsigned char)*end != (unsigned char)ch)
        return 0;
    return 1;
}

int main(void)
{
    char buf[] = "42abc";
    char *end = (char *)1;
    struct ld b;
    long double v;

    errno = 7;
    v = strtold(buf, &end);
    b = bits(v);
    if (b.mant != 0xa800000000000000ULL || b.exp != 0x4004 || errno != 7
        || end != buf + 2 || end[0] != 'a' || end[-1] != '2')
        return 2;
    errno = 7;
    v = strtold("42", 0);
    b = bits(v);
    if (b.mant != 0xa800000000000000ULL || b.exp != 0x4004 || errno != 7)
        return 3;

    if (!one("  -42", 0xa800000000000000ULL, 0xc004, 7, 5, 0))
        return 4;
    if (!one("1e", 0x8000000000000000ULL, 0x3fff, 7, 1, 'e'))
        return 5;
    if (!one("1e+", 0x8000000000000000ULL, 0x3fff, 7, 1, 'e'))
        return 6;
    if (!one("1e2", 0xc800000000000000ULL, 0x4005, 7, 3, 0))
        return 7;
    if (!one(".5", 0x8000000000000000ULL, 0x3ffe, 7, 2, 0))
        return 8;
    if (!one("-0", 0, 0x8000, 7, 2, 0))
        return 9;
    if (!one("0.1", 0xcccccccccccccccdULL, 0x3ffb, 7, 3, 0))
        return 10;
    if (!one("9007199254740993", 0x8000000000000400ULL, 0x4034, 7, 16, 0))
        return 11;
    if (!one("1.0000000000000002", 0x8000000000000735ULL, 0x3fff, 7, 18, 0))
        return 12;
    if (!one("0x1.00000000000008p0", 0x8000000000000400ULL, 0x3fff, 7, 20, 0))
        return 13;

    if (!one("inf", 0x8000000000000000ULL, 0x7fff, 7, 3, 0))
        return 14;
    if (!one("info", 0x8000000000000000ULL, 0x7fff, 7, 3, 'o'))
        return 15;
    if (!one("infinityx", 0x8000000000000000ULL, 0x7fff, 7, 8, 'x'))
        return 16;
    if (!one("infinite", 0x8000000000000000ULL, 0x7fff, 7, 3, 'i'))
        return 17;
    if (!one("-Inf", 0x8000000000000000ULL, 0xffff, 7, 4, 0))
        return 18;

    if (!one("nan", 0xc000000000000000ULL, 0x7fff, 7, 3, 0))
        return 19;
    if (!one("nan(2)", 0xc000000000000002ULL, 0x7fff, 7, 6, 0))
        return 20;
    if (!one("nan(2)xyz", 0xc000000000000002ULL, 0x7fff, 7, 6, 'x'))
        return 21;
    if (!one("nan(", 0xc000000000000000ULL, 0x7fff, 7, 3, '('))
        return 22;
    if (!one("nan(0x10)", 0xc000000000000010ULL, 0x7fff, 7, 9, 0))
        return 23;
    if (!one("-nan", 0xc000000000000000ULL, 0xffff, 7, 4, 0))
        return 24;

    if (!one("   xyz", 0, 0, 7, 0, ' '))
        return 25;
    if (!one("+", 0, 0, 7, 0, '+'))
        return 26;
    if (!one("", 0, 0, 7, 0, 0))
        return 27;
    if (!one("in", 0, 0, 7, 0, 'i'))
        return 28;
    if (!one("0x", 0, 0, 7, 1, 'x'))
        return 29;
    if (!one("0xinf", 0, 0, 7, 1, 'x'))
        return 30;
    if (!one("0x1.8p1", 0xc000000000000000ULL, 0x4000, 7, 7, 0))
        return 31;
    if (!one("0x1p", 0x8000000000000000ULL, 0x3fff, 7, 3, 'p'))
        return 32;

    if (!one("1e+2abc", 0xc800000000000000ULL, 0x4005, 7, 4, 'a'))
        return 33;
    if (!one("1.5e+1x", 0xf000000000000000ULL, 0x4002, 7, 6, 'x'))
        return 34;
    if (!one("5.", 0xa000000000000000ULL, 0x4001, 7, 2, 0))
        return 35;
    if (!one("16777217", 0x8000008000000000ULL, 0x4017, 7, 8, 0))
        return 36;
    if (!one("1.0000001788139343", 0x8000017fffffff0fULL, 0x3fff, 7, 18, 0))
        return 37;
    if (!one("1e39", 0xbc143fa4e250eb31ULL, 0x4080, 7, 4, 0))
        return 38;
    if (!one("-1e39", 0xbc143fa4e250eb31ULL, 0xc080, 7, 5, 0))
        return 39;
    if (!one("1e-46", 0x9226712162ab070eULL, 0x3f66, 7, 5, 0))
        return 40;
    if (!one("-1e-46", 0x9226712162ab070eULL, 0xbf66, 7, 6, 0))
        return 41;
    if (!one("0x1p128", 0x8000000000000000ULL, 0x407f, 7, 7, 0))
        return 42;
    if (!one("0x1p-149", 0x8000000000000000ULL, 0x3f6a, 7, 8, 0))
        return 43;
    if (!one("0x1.000002p0", 0x8000010000000000ULL, 0x3fff, 7, 12, 0))
        return 44;
    if (!one("nan(0x800000)", 0xc000000000800000ULL, 0x7fff, 7, 13, 0))
        return 45;

    if (!one("1e4932", 0xd72cb2a95c7ef6cdULL, 0x7ffe, 7, 6, 0))
        return 46;
    if (!one("-1e4932", 0xd72cb2a95c7ef6cdULL, 0xfffe, 7, 7, 0))
        return 47;
    if (!one("1e4933", 0x8000000000000000ULL, 0x7fff, 34, 6, 0))
        return 48;
    if (!one("0e4932", 0, 0, 7, 6, 0))
        return 49;
    if (!one("1e-4951", 0, 0, 34, 7, 0))
        return 50;
    if (!one("-1e-4951", 0, 0x8000, 34, 8, 0))
        return 51;
    if (!one("0x1p16384", 0x8000000000000000ULL, 0x7fff, 34, 9, 0))
        return 52;
    if (!one("1.18973149535723176502e+4932", 0xffffffffffffffffULL, 0x7ffe, 7, 28, 0))
        return 53;
    if (!one("3.36210314311209350626e-4932", 0x8000000000000000ULL, 0x0001, 7, 28, 0))
        return 54;
    if (!one("1.0000000000000000002", 0x8000000000000002ULL, 0x3fff, 7, 21, 0))
        return 55;
    if (!one("0x1p-16445", 0x0000000000000001ULL, 0x0000, 7, 10, 0))
        return 56;
    if (!one("0x1p-16384", 0x2000000000000000ULL, 0x0000, 7, 10, 0))
        return 64;
    if (!one("-0x1p-16445", 0x0000000000000001ULL, 0x8000, 7, 11, 0))
        return 57;
    if (!one("0x1p-16383", 0x4000000000000000ULL, 0x0000, 7, 10, 0))
        return 58;
    if (!one("0x0.8p-16382", 0x4000000000000000ULL, 0x0000, 7, 12, 0))
        return 59;
    if (!one("0x8000000000000000p-16445", 0x8000000000000000ULL, 0x0001, 7, 25, 0))
        return 60;
    if (!one("0x1.8p-16445", 0x0000000000000002ULL, 0x0000, 34, 12, 0))
        return 61;
    if (!one("0x1p-16446", 0, 0, 34, 10, 0))
        return 62;
    /* Still tiny after full-precision rounding, so the minimum normal sets ERANGE. */
    if (!one("0x0.ffffffffffffffffp-16382", 0x8000000000000000ULL, 0x0001, 34, 27, 0))
        return 65;
    if (!one("0x1p-16382", 0x8000000000000000ULL, 0x0001, 7, 10, 0))
        return 66;
    if (!one("0x1.0000000000000001p-16382", 0x8000000000000000ULL, 0x0001, 7, 27, 0))
        return 67;
    if (!one("3.36210314311209350616790262949280826293234079057237e-4932",
            0x8000000000000000ULL, 0x0001, 34, 58, 0))
        return 68;

    if (write(1, "ok\n", 3) != 3)
        return 63;
    return 0;
}
