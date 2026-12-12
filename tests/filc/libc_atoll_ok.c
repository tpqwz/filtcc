#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    errno = 7;
    if (atoll("42abc") != 42 || errno != 7)
        return 2;
    if (atoll("5") != 5 || errno != 7)
        return 3;
    if (atoll("  -42") != -42)
        return 4;
    if (atoll("\t\n\v\f\r 8") != 8)
        return 5;
    if (atoll("+10") != 10 || atoll("-0") != 0)
        return 6;
    if (atoll("010") != 10 || atoll("0x10") != 0 || atoll("00042") != 42)
        return 7;

    errno = 7;
    if (atoll("   xyz") != 0 || errno != 7)
        return 8;
    if (atoll("+") != 0 || atoll("++1") != 0 || errno != 7)
        return 9;

    errno = 7;
    if (atoll("2147483648") != 2147483648LL || errno != 7)
        return 10;
    if (atoll("9223372036854775807") != 9223372036854775807LL || errno != 7)
        return 11;
    if (atoll("-9223372036854775808") != -9223372036854775807LL - 1
        || errno != 7)
        return 12;

    errno = 7;
    if (atoll("9223372036854775808") != 9223372036854775807LL
        || errno != ERANGE)
        return 13;
    errno = 7;
    if (atoll("-9223372036854775809") != -9223372036854775807LL - 1
        || errno != ERANGE)
        return 14;
    errno = 7;
    if (atoll("999999999999999999999") != 9223372036854775807LL
        || errno != ERANGE)
        return 15;

    if (write(1, "ok\n", 3) != 3)
        return 16;
    return 0;
}
