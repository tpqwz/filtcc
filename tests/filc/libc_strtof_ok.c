#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

static unsigned bits(float f)
{
    union { unsigned u; float f; } u;
    u.f = f;
    return u.u;
}

/* ch < 0 skips the character check. off is from the original pointer. */
static int one(const char *s, unsigned want, int err, int off, int ch)
{
    char *end = (char *)1;
    float v;

    errno = 7;
    v = strtof(s, &end);
    if (bits(v) != want || errno != err)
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
    float v;

    errno = 7;
    v = strtof(buf, &end);
    if (bits(v) != 0x42280000u || errno != 7
        || end != buf + 2 || end[0] != 'a' || end[-1] != '2')
        return 2;
    errno = 7;
    if (bits(strtof("42", 0)) != 0x42280000u || errno != 7)
        return 3;

    if (!one("  -42", 0xc2280000u, 7, 5, 0))
        return 4;
    if (!one("1e", 0x3f800000u, 7, 1, 'e'))
        return 5;
    if (!one("1e+", 0x3f800000u, 7, 1, 'e'))
        return 6;
    if (!one("1e2", 0x42c80000u, 7, 3, 0))
        return 7;
    if (!one("1e+2abc", 0x42c80000u, 7, 4, 'a'))
        return 8;
    if (!one("1.5e+1x", 0x41700000u, 7, 6, 'x'))
        return 9;
    if (!one(".5", 0x3f000000u, 7, 2, 0))
        return 10;
    if (!one("5.", 0x40a00000u, 7, 2, 0))
        return 11;
    if (!one("-0", 0x80000000u, 7, 2, 0))
        return 12;
    if (!one("0.1", 0x3dcccccdu, 7, 3, 0))
        return 13;
    if (!one("16777217", 0x4b800000u, 7, 8, 0))
        return 14;
    if (!one("16777218", 0x4b800001u, 7, 8, 0))
        return 15;
    if (!one("1.0000001788139343", 0x3f800001u, 7, 18, 0))
        return 16;

    if (!one("inf", 0x7f800000u, 7, 3, 0))
        return 17;
    if (!one("info", 0x7f800000u, 7, 3, 'o'))
        return 18;
    if (!one("infinityx", 0x7f800000u, 7, 8, 'x'))
        return 19;
    if (!one("infinite", 0x7f800000u, 7, 3, 'i'))
        return 20;
    if (!one("-Inf", 0xff800000u, 7, 4, 0))
        return 21;

    if (!one("nan", 0x7fc00000u, 7, 3, 0))
        return 22;
    if (!one("nan(2)", 0x7fc00002u, 7, 6, 0))
        return 23;
    if (!one("nan(2)xyz", 0x7fc00002u, 7, 6, 'x'))
        return 24;
    if (!one("nan(", 0x7fc00000u, 7, 3, '('))
        return 25;
    if (!one("nanfoo", 0x7fc00000u, 7, 3, 'f'))
        return 26;
    if (!one("nan(0x10)", 0x7fc00010u, 7, 9, 0))
        return 27;
    if (!one("nan(0x7fffff)", 0x7fffffffu, 7, 13, 0))
        return 28;
    if (!one("nan(0x800000)", 0x7fc00000u, 7, 13, 0))
        return 29;
    if (!one("-nan", 0xffc00000u, 7, 4, 0))
        return 30;

    if (!one("   xyz", 0, 7, 0, ' '))
        return 31;
    if (!one("+", 0, 7, 0, '+'))
        return 32;
    if (!one("", 0, 7, 0, 0))
        return 33;
    if (!one("in", 0, 7, 0, 'i'))
        return 34;
    if (!one("0x", 0, 7, 1, 'x'))
        return 35;
    if (!one("0xinf", 0, 7, 1, 'x'))
        return 36;
    if (!one("0x1.8p1", 0x40400000u, 7, 7, 0))
        return 37;
    if (!one("0x1p", 0x3f800000u, 7, 3, 'p'))
        return 38;
    if (!one("0x1.000002p0", 0x3f800001u, 7, 12, 0))
        return 39;
    if (!one("0x1.000001p0", 0x3f800000u, 7, 12, 0))
        return 40;

    if (!one("1e39", 0x7f800000u, 34, 4, 0))
        return 41;
    if (!one("-1e39", 0xff800000u, 34, 5, 0))
        return 42;
    if (!one("1e38", 0x7e967699u, 7, 4, 0))
        return 43;
    if (!one("3.402823466e+38", 0x7f7fffffu, 7, 15, 0))
        return 44;
    if (!one("0e39", 0, 7, 4, 0))
        return 45;
    if (!one("1e-46", 0, 34, 5, 0))
        return 46;
    if (!one("-1e-46", 0x80000000u, 34, 6, 0))
        return 47;
    if (!one("1e-45", 0x00000001u, 34, 5, 0))
        return 48;
    if (!one("1.17549435e-38", 0x00800000u, 7, 14, 0))
        return 49;
    if (!one("0x1p128", 0x7f800000u, 34, 7, 0))
        return 50;
    if (!one("0x1p-149", 0x00000001u, 7, 8, 0))
        return 51;
    if (!one("0x1p-150", 0, 34, 8, 0))
        return 52;

    if (write(1, "ok\n", 3) != 3)
        return 53;
    return 0;
}
