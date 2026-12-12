#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    char buf[] = "42abc";
    char small[] = "Z";
    char *end;
    char *saved;
    long long v;

    errno = 7;
    end = small;
    v = strtoll(buf, &end, 10);
    if (v != 42 || end[0] != 'a' || end[-1] != '2' || end[2] != 'c'
        || errno != 7)
        return 2;
    if (strtoll("5", 0, 10) != 5 || errno != 7)
        return 3;
    if (strtoll("  -42", 0, 10) != -42)
        return 4;
    if (strtoll("\t\n\v\f\r 8", 0, 10) != 8)
        return 5;
    if (strtoll("+10", 0, 10) != 10 || strtoll("-0", 0, 10) != 0)
        return 6;
    if (strtoll("0x10", 0, 0) != 16 || strtoll("0X10", 0, 16) != 16)
        return 7;
    if (strtoll("ff", 0, 16) != 255 || strtoll("FF", 0, 16) != 255)
        return 8;
    if (strtoll("010", 0, 0) != 8 || strtoll("010", 0, 8) != 8
        || strtoll("010", 0, 10) != 10)
        return 9;
    if (strtoll("10", 0, 2) != 2)
        return 10;

    saved = "0xG";
    end = 0;
    errno = 7;
    v = strtoll(saved, &end, 0);
    if (v != 0 || errno != 7 || end != saved + 1 || *end != 'x')
        return 11;
    saved = "08";
    v = strtoll(saved, &end, 0);
    if (v != 0 || end != saved + 1 || *end != '8')
        return 12;
    saved = "0x10";
    v = strtoll(saved, &end, 10);
    if (v != 0 || end != saved + 1 || *end != 'x')
        return 13;

    saved = "   xyz";
    errno = 7;
    v = strtoll(saved, &end, 10);
    if (v != 0 || errno != 7 || end != saved)
        return 14;
    saved = "+";
    v = strtoll(saved, &end, 10);
    if (v != 0 || errno != 7 || end != saved)
        return 15;

    saved = "10";
    end = saved + 1;
    errno = 7;
    v = strtoll(saved, &end, 1);
    if (v != 0 || errno != EINVAL || end != saved + 1)
        return 16;
    errno = 7;
    v = strtoll(saved, &end, 37);
    if (v != 0 || errno != EINVAL || end != saved + 1)
        return 17;

    errno = 7;
    v = strtoll("9223372036854775807", &end, 10);
    if (v != 9223372036854775807LL || errno != 7 || *end != 0)
        return 18;
    v = strtoll("-9223372036854775808", &end, 10);
    if (v != -9223372036854775807LL - 1 || errno != 7 || *end != 0)
        return 19;
    errno = 7;
    saved = "9223372036854775808";
    v = strtoll(saved, &end, 10);
    if (v != 9223372036854775807LL || errno != ERANGE || end != saved + 19)
        return 20;
    saved = "-9223372036854775809";
    v = strtoll(saved, &end, 10);
    if (v != -9223372036854775807LL - 1 || errno != ERANGE
        || end != saved + 20)
        return 21;
    saved = "999999999999999999999abc";
    v = strtoll(saved, &end, 10);
    if (v != 9223372036854775807LL || errno != ERANGE || *end != 'a')
        return 22;

    if (write(1, "ok\n", 3) != 3)
        return 23;
    return 0;
}
