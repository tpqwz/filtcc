#include <errno.h>
#include <locale.h>
#include <string.h>
#include <unistd.h>

extern void *malloc(unsigned long);

int main(void)
{
    char *s;
    char *p;

    errno = 7;
    s = setlocale(LC_ALL, 0);
    if (!s || strcmp(s, "C") != 0 || errno != 7)
        return 2;
    s = setlocale(LC_COLLATE, "POSIX");
    if (!s || strcmp(s, "POSIX") != 0 || errno != 7)
        return 3;
    s = setlocale(LC_TIME, 0);
    if (!s || strcmp(s, "POSIX") != 0)
        return 4;
    s = setlocale(LC_MESSAGES, "");
    if (s || errno != EINVAL)
        return 5;
    s = setlocale(LC_CTYPE, 0);
    if (!s || strcmp(s, "POSIX") != 0)
        return 6;
    errno = 7;
    s = setlocale(LC_NUMERIC, "C.UTF-8");
    if (s || errno != EINVAL)
        return 7;
    s = setlocale(LC_MONETARY, 0);
    if (!s || strcmp(s, "POSIX") != 0)
        return 8;
    errno = 7;
    s = setlocale(LC_ALL, "C");
    if (!s || strcmp(s, "C") != 0 || errno != 7)
        return 9;
    p = malloc(4);
    if (!p)
        return 10;
    p[0] = 'x';
    p[1] = 'x';
    p[2] = 'x';
    p[3] = 'x';
    s = setlocale(99, p);
    if (s || errno != EINVAL)
        return 11;
    s = setlocale(LC_ALL, 0);
    if (!s || strcmp(s, "C") != 0)
        return 12;
    s = setlocale(-1, 0);
    if (s || errno != EINVAL)
        return 13;
    s = setlocale(LC_IDENTIFICATION, 0);
    if (!s || strcmp(s, "C") != 0)
        return 14;
    if (write(1, "ok\n", 3) != 3)
        return 15;
    return 0;
}
