#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

static unsigned long long bits(double d)
{
    union { unsigned long long u; double d; } u;
    u.d = d;
    return u.u;
}

/* ch < 0 skips the character check. off is from the original pointer. */
static int one(const char *s, unsigned long long want, int err, int off, int ch)
{
    char *end = (char *)1;
    double v;

    errno = 7;
    v = strtod(s, &end);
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
    double v;

    errno = 7;
    v = strtod(buf, &end);
    if (bits(v) != 0x4045000000000000ULL || errno != 7
        || end != buf + 2 || end[0] != 'a' || end[-1] != '2')
        return 2;
    errno = 7;
    if (bits(strtod("42", 0)) != 0x4045000000000000ULL || errno != 7)
        return 3;

    if (!one("  -42", 0xc045000000000000ULL, 7, 5, 0))
        return 4;
    if (!one("1e", 0x3ff0000000000000ULL, 7, 1, 'e'))
        return 5;
    if (!one("1e+", 0x3ff0000000000000ULL, 7, 1, 'e'))
        return 6;
    if (!one("1e2", 0x4059000000000000ULL, 7, 3, 0))
        return 7;
    if (!one("1e+2abc", 0x4059000000000000ULL, 7, 4, 'a'))
        return 8;
    if (!one("1.5e+1x", 0x402e000000000000ULL, 7, 6, 'x'))
        return 9;
    if (!one("  \t1", 0x3ff0000000000000ULL, 7, 4, 0))
        return 10;
    if (!one(".5", 0x3fe0000000000000ULL, 7, 2, 0))
        return 11;
    if (!one("5.", 0x4014000000000000ULL, 7, 2, 0))
        return 12;
    if (!one("-0", 0x8000000000000000ULL, 7, 2, 0))
        return 13;

    if (!one("inf", 0x7ff0000000000000ULL, 7, 3, 0))
        return 14;
    if (!one("INF", 0x7ff0000000000000ULL, 7, 3, 0))
        return 15;
    if (!one("info", 0x7ff0000000000000ULL, 7, 3, 'o'))
        return 16;
    if (!one("infinityx", 0x7ff0000000000000ULL, 7, 8, 'x'))
        return 17;
    if (!one("infinite", 0x7ff0000000000000ULL, 7, 3, 'i'))
        return 18;
    if (!one("  infinityx", 0x7ff0000000000000ULL, 7, 10, 'x'))
        return 19;
    if (!one("  +inf", 0x7ff0000000000000ULL, 7, 6, 0))
        return 20;
    if (!one("-Inf", 0xfff0000000000000ULL, 7, 4, 0))
        return 21;

    if (!one("nan", 0x7ff8000000000000ULL, 7, 3, 0))
        return 22;
    if (!one("nan(2)", 0x7ff8000000000002ULL, 7, 6, 0))
        return 23;
    if (!one("nan(2)xyz", 0x7ff8000000000002ULL, 7, 6, 'x'))
        return 24;
    if (!one("nan(", 0x7ff8000000000000ULL, 7, 3, '('))
        return 25;
    if (!one("nan(2", 0x7ff8000000000000ULL, 7, 3, '('))
        return 26;
    if (!one("nanfoo", 0x7ff8000000000000ULL, 7, 3, 'f'))
        return 27;
    if (!one("nan()", 0x7ff8000000000000ULL, 7, 5, 0))
        return 28;
    if (!one("nan(foo)z", 0x7ff8000000000000ULL, 7, 8, 'z'))
        return 29;
    if (!one("-nan", 0xfff8000000000000ULL, 7, 4, 0))
        return 30;

    if (!one("   xyz", 0, 7, 0, ' '))
        return 31;
    if (!one("+", 0, 7, 0, '+'))
        return 32;
    if (!one("++1", 0, 7, 0, '+'))
        return 33;
    if (!one("", 0, 7, 0, 0))
        return 34;
    if (!one(".e1", 0, 7, 0, '.'))
        return 35;
    if (!one("-.", 0, 7, 0, '-'))
        return 36;
    if (!one("in", 0, 7, 0, 'i'))
        return 37;

    if (!one("0x", 0, 7, 1, 'x'))
        return 38;
    if (!one("0xp1", 0, 7, 1, 'x'))
        return 39;
    if (!one("0xinf", 0, 7, 1, 'x'))
        return 40;
    if (!one("0x.p1", 0, 7, 1, 'x'))
        return 41;
    if (!one("0x1.8p1", 0x4008000000000000ULL, 7, 7, 0))
        return 42;
    if (!one("0x1.8", 0x3ff8000000000000ULL, 7, 5, 0))
        return 43;
    if (!one("0x.8p1", 0x3ff0000000000000ULL, 7, 6, 0))
        return 44;
    if (!one("0x1p", 0x3ff0000000000000ULL, 7, 3, 'p'))
        return 45;
    if (!one("0x1p+", 0x3ff0000000000000ULL, 7, 3, 'p'))
        return 46;
    if (!one("0x1.8p+2", 0x4018000000000000ULL, 7, 8, 0))
        return 47;
    if (!one("0X10", 0x4030000000000000ULL, 7, 4, 0))
        return 48;

    if (!one("1e309", 0x7ff0000000000000ULL, 34, 5, 0))
        return 49;
    if (!one("0e309", 0, 7, 5, 0))
        return 50;
    if (!one("-1e-400", 0x8000000000000000ULL, 34, 7, 0))
        return 51;

    if (write(1, "ok\n", 3) != 3)
        return 52;
    return 0;
}
