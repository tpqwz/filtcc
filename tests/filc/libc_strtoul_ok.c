#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

int main(void)
{
    char buf[] = "42abc";
    char small[] = "Z";
    char *end;
    char *saved;
    unsigned long v;

    errno = 7;
    end = small;
    v = strtoul(buf, &end, 10);
    if (v != 42 || end[0] != 'a' || end[-1] != '2' || end[2] != 'c'
        || errno != 7)
        return 2;
    if (strtoul("5", 0, 10) != 5 || errno != 7)
        return 3;
    if (strtoul("  -42", 0, 10) != 0UL - 42UL)
        return 4;
    if (strtoul("-1", 0, 10) != ~0UL || strtoul("-0", 0, 10) != 0)
        return 5;
    if (strtoul("+10", 0, 10) != 10)
        return 6;
    if (strtoul("0x10", 0, 0) != 16 || strtoul("010", 0, 0) != 8
        || strtoul("010", 0, 10) != 10)
        return 7;
    if (strtoul("ff", 0, 16) != 255 || strtoul("10", 0, 2) != 2)
        return 8;

    saved = "0xG";
    errno = 7;
    v = strtoul(saved, &end, 0);
    if (v != 0 || errno != 7 || end != saved + 1 || *end != 'x')
        return 9;
    saved = "08";
    v = strtoul(saved, &end, 0);
    if (v != 0 || end != saved + 1 || *end != '8')
        return 10;

    saved = "   xyz";
    errno = 7;
    v = strtoul(saved, &end, 10);
    if (v != 0 || errno != 7 || end != saved)
        return 11;

    saved = "10";
    end = saved + 1;
    errno = 7;
    v = strtoul(saved, &end, 37);
    if (v != 0 || errno != EINVAL || end != saved + 1)
        return 12;

    errno = 7;
    v = strtoul("18446744073709551615", &end, 10);
    if (v != ~0UL || errno != 7 || *end != 0)
        return 13;
    saved = "-18446744073709551615";
    v = strtoul(saved, &end, 10);
    if (v != 1 || errno != 7 || *end != 0)
        return 14;
    errno = 7;
    saved = "18446744073709551616";
    v = strtoul(saved, &end, 10);
    if (v != ~0UL || errno != ERANGE || end != saved + 20)
        return 15;
    saved = "-18446744073709551616";
    v = strtoul(saved, &end, 10);
    if (v != ~0UL || errno != ERANGE || end != saved + 21)
        return 16;
    saved = "999999999999999999999abc";
    v = strtoul(saved, &end, 10);
    if (v != ~0UL || errno != ERANGE || *end != 'a')
        return 17;

    if (write(1, "ok\n", 3) != 3)
        return 18;
    return 0;
}
