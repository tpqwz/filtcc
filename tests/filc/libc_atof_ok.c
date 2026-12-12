#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

static unsigned long long bits(double d)
{
    union { unsigned long long u; double d; } u;
    u.d = d;
    return u.u;
}

static int one(const char *s, unsigned long long want, int err)
{
    double v;
    errno = 7;
    v = atof(s);
    if (bits(v) != want || errno != err)
        return 0;
    return 1;
}

int main(void)
{
    if (atof("3.5") != 3.5 || atof("0.1") != 0.1 || atof("1e2") != 100.0)
        return 2;
    if (!one("42abc", 0x4045000000000000ULL, 7))
        return 3;
    if (!one("  -42", 0xc045000000000000ULL, 7))
        return 4;
    if (!one("-0", 0x8000000000000000ULL, 7))
        return 5;
    if (!one(".5", 0x3fe0000000000000ULL, 7))
        return 6;
    if (!one("1e", 0x3ff0000000000000ULL, 7))
        return 7;
    if (!one("1.0000000000000002", 0x3ff0000000000001ULL, 7))
        return 8;
    if (!one("9007199254740993", 0x4340000000000000ULL, 7))
        return 9;
    if (!one("0x1.8p1", 0x4008000000000000ULL, 7))
        return 10;
    if (!one("0X10", 0x4030000000000000ULL, 7))
        return 11;
    if (!one("0x", 0, 7) || !one("0xp1", 0, 7))
        return 12;
    if (!one("0x1p-1074", 0x0000000000000001ULL, 7))
        return 13;
    if (!one("inf", 0x7ff0000000000000ULL, 7))
        return 14;
    if (!one("-Inf", 0xfff0000000000000ULL, 7))
        return 15;
    if (!one("info", 0x7ff0000000000000ULL, 7))
        return 16;
    if (!one("in", 0, 7) || !one("   xyz", 0, 7) || !one("+", 0, 7))
        return 17;
    if (!one("nan", 0x7ff8000000000000ULL, 7))
        return 18;
    if (!one("nan(2)", 0x7ff8000000000002ULL, 7))
        return 19;
    if (!one("-nan", 0xfff8000000000000ULL, 7))
        return 20;
    if (!one("nan(foo)", 0x7ff8000000000000ULL, 7))
        return 21;
    errno = 7;
    if (!one("1e309", 0x7ff0000000000000ULL, 34))
        return 22;
    if (!one("-1e309", 0xfff0000000000000ULL, 34))
        return 23;
    if (!one("1e-400", 0, 34))
        return 24;
    if (!one("-1e-400", 0x8000000000000000ULL, 34))
        return 25;
    if (!one("0e309", 0, 7))
        return 26;
    if (!one("1e308", 0x7fe1ccf385ebc8a0ULL, 7))
        return 27;
    if (!one("1.7976931348623157e+308", 0x7fefffffffffffffULL, 7))
        return 28;
    if (!one("1e-308", 0x000730d67819e8d2ULL, 34))
        return 29;
    if (!one("0x1p1024", 0x7ff0000000000000ULL, 34))
        return 30;

    if (write(1, "ok\n", 3) != 3)
        return 31;
    return 0;
}
