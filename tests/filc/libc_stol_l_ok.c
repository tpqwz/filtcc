#include <errno.h>
#include <unistd.h>

long strtol_l(const char *, char **, int, void *);
unsigned long strtoul_l(const char *, char **, int, void *);
long long strtoll_l(const char *, char **, int, void *);
unsigned long long strtoull_l(const char *, char **, int, void *);
long wcstol_l(const int *, int **, int, void *);
long long wcstoll_l(const int *, int **, int, void *);
unsigned long wcstoul_l(const int *, int **, int, void *);
unsigned long long wcstoull_l(const int *, int **, int, void *);

/* Locale pointer is not read. A bad base does not touch the subject. */
int main(void)
{
    long (*sl)(const char *, char **, int, void *);
    long (*wl)(const int *, int **, int, void *);
    char buf[] = "42abc";
    char *end;
    char *mark;
    int w[8];
    int *we;
    int i;

    sl = strtol_l;
    wl = wcstol_l;
    errno = 7;
    end = 0;
    if (sl(buf, &end, 10, (void *)1) != 42 || errno != 7
        || end != buf + 2 || end[0] != 'a')
        return 2;
    if (strtol_l("  -42", 0, 10, 0) != -42)
        return 3;
    if (strtol_l("0x10", 0, 0, (void *)1) != 16)
        return 4;
    if (strtol_l("010", 0, 0, (void *)1) != 8)
        return 5;
    mark = buf + 1;
    errno = 7;
    if (strtol_l(0, &mark, 1, 0) != 0 || errno != 22 || mark != buf + 1)
        return 6;
    errno = 7;
    if (strtol_l("9223372036854775808", 0, 10, (void *)1)
            != 9223372036854775807L
        || errno != 34)
        return 7;

    errno = 7;
    if (strtoul_l("-1", 0, 10, (void *)1) != ~0UL || errno != 7)
        return 8;
    errno = 7;
    if (strtoul_l("18446744073709551616", 0, 10, 0) != ~0UL || errno != 34)
        return 9;

    errno = 7;
    if (strtoll_l("0x10", 0, 0, (void *)1) != 16 || errno != 7)
        return 10;
    errno = 7;
    if (strtoll_l("-9223372036854775809", 0, 10, 0)
            != -9223372036854775807LL - 1
        || errno != 34)
        return 11;

    errno = 7;
    if (strtoull_l("-2", 0, 10, (void *)1) != ~0ULL - 1 || errno != 7)
        return 12;
    errno = 7;
    if (strtoull_l("18446744073709551616", 0, 10, 0) != ~0ULL || errno != 34)
        return 13;

    for (i = 0; i < 8; i++)
        w[i] = 0;
    w[0] = ' ';
    w[1] = '-';
    w[2] = '4';
    w[3] = '2';
    w[4] = 'x';
    errno = 7;
    we = 0;
    if (wl(w, &we, 10, (void *)1) != -42 || errno != 7 || we != w + 4)
        return 14;
    w[0] = '1';
    w[1] = '0';
    w[2] = 0;
    if (wcstoll_l(w, 0, 10, 0) != 10)
        return 15;
    w[0] = '0';
    w[1] = 'x';
    w[2] = '1';
    w[3] = '0';
    w[4] = 0;
    if (wcstoul_l(w, &we, 0, (void *)1) != 16 || we != w + 4)
        return 16;
    w[0] = 'f';
    w[1] = 'f';
    w[2] = 256;
    w[3] = 0;
    errno = 7;
    if (wcstoull_l(w, &we, 16, (void *)1) != 255 || errno != 7 || we != w + 2)
        return 17;

    if (write(1, "ok\n", 3) != 3)
        return 18;
    return 0;
}
