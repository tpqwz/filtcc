#include <errno.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    const char *s, *u;

    errno = 7;
    s = strerror(0);
    if (strcmp(s, "Success") != 0 || errno != 7)
        return 2;
    if (strcmp(strerror(ENOENT), "No such file or directory") != 0)
        return 3;
    if (strcmp(strerror(EBADF), "Bad file descriptor") != 0)
        return 4;
    if (strcmp(strerror(ENOMEM), "Cannot allocate memory") != 0)
        return 5;
    if (strcmp(strerror(41), "Unknown error 41") != 0)
        return 6;
    if (strcmp(strerror(58), "Unknown error 58") != 0)
        return 7;
    u = strerror(-1);
    if (s == u || strcmp(u, "Unknown error -1") != 0)
        return 8;
    if (strcmp(s, "Success") != 0)
        return 9;
    if (strcmp(strerror(134), "Unknown error 134") != 0)
        return 10;
    if (strcmp(strerror(99999), "Unknown error 99999") != 0)
        return 11;
    if (strcmp(strerror(-2147483647 - 1), "Unknown error -2147483648") != 0)
        return 12;
    if (strcmp(strerror(2), "No such file or directory") != 0)
        return 13;
    if (strcmp(s, "Success") != 0)
        return 14;
    if (errno != 7)
        return 15;
    if (write(1, "ok\n", 3) != 3)
        return 16;
    return 0;
}
