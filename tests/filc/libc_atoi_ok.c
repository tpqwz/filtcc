#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    errno = 7;
    if (atoi("42abc") != 42 || errno != 7)
        return 2;
    if (atoi("5") != 5 || errno != 7)
        return 3;
    if (atoi("  -42") != -42)
        return 4;
    if (atoi("\t\n\v\f\r 8") != 8)
        return 5;
    if (atoi("+10") != 10 || atoi("-0") != 0)
        return 6;
    if (atoi("010") != 10 || atoi("0x10") != 0 || atoi("00042") != 42)
        return 7;

    errno = 7;
    if (atoi("   xyz") != 0 || errno != 7)
        return 8;
    if (atoi("+") != 0 || atoi("++1") != 0 || errno != 7)
        return 9;

    errno = 7;
    if (atoi("2147483647") != 2147483647 || errno != 7)
        return 10;
    if (atoi("2147483648") != -2147483647 - 1 || errno != 7)
        return 11;
    if (atoi("2147483649") != -2147483647 || errno != 7)
        return 12;
    if (atoi("-2147483648") != -2147483647 - 1 || errno != 7)
        return 13;
    if (atoi("-2147483649") != 2147483647 || errno != 7)
        return 14;
    if (atoi("9223372036854775807") != -1 || errno != 7)
        return 15;

    errno = 7;
    if (atoi("9223372036854775808") != -1 || errno != ERANGE)
        return 16;
    errno = 7;
    if (atoi("-9223372036854775808") != 0 || errno != 7)
        return 17;
    errno = 7;
    if (atoi("-9223372036854775809") != 0 || errno != ERANGE)
        return 18;
    errno = 7;
    if (atoi("999999999999999999999") != -1 || errno != ERANGE)
        return 19;

    if (write(1, "ok\n", 3) != 3)
        return 20;
    return 0;
}
