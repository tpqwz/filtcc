#include <errno.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    char high[] = "\x80";
    char low[] = "\x01";

    errno = 7;
    if (strcoll("a", "b") >= 0 || strcoll("b", "a") <= 0)
        return 2;
    if (strcoll("a", "a") != 0 || strcoll("", "") != 0)
        return 3;
    if (strcoll("", "a") >= 0 || strcoll("ab", "a") <= 0)
        return 4;
    if (strcoll(high, low) <= 0 || strcoll(low, high) >= 0)
        return 5;
    if (errno != 7)
        return 6;
    if (write(1, "ok\n", 3) != 3)
        return 7;
    return 0;
}
