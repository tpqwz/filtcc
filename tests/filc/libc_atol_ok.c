#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    errno = 7;
    if (atol("42abc") != 42 || errno != 7)
        return 2;
    if (atol("5") != 5 || errno != 7)
        return 3;
    if (atol("  -42") != -42)
        return 4;
    if (atol("\t\n\v\f\r 8") != 8)
        return 5;
    if (atol("+10") != 10 || atol("-0") != 0)
        return 6;
    if (atol("010") != 10 || atol("0x10") != 0 || atol("00042") != 42)
        return 7;

    errno = 7;
    if (atol("   xyz") != 0 || errno != 7)
        return 8;
    if (atol("+") != 0 || atol("++1") != 0 || errno != 7)
        return 9;

    errno = 7;
    if (atol("2147483648") != 2147483648L || errno != 7)
        return 10;
    if (atol("9223372036854775807") != 9223372036854775807L || errno != 7)
        return 11;
    if (atol("-9223372036854775808") != -9223372036854775807L - 1
        || errno != 7)
        return 12;

    errno = 7;
    if (atol("9223372036854775808") != 9223372036854775807L
        || errno != ERANGE)
        return 13;
    errno = 7;
    if (atol("-9223372036854775809") != -9223372036854775807L - 1
        || errno != ERANGE)
        return 14;
    errno = 7;
    if (atol("999999999999999999999") != 9223372036854775807L
        || errno != ERANGE)
        return 15;

    if (write(1, "ok\n", 3) != 3)
        return 16;
    return 0;
}
