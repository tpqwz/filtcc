#include <errno.h>
#include <unistd.h>

extern double strtod_l(const char *, char **, void *);

static unsigned long long bits(double x)
{
    union { double x; unsigned long long u; } u;
    u.x = x;
    return u.u;
}

int main(void)
{
    char buf[] = "1.5x";
    char *end = (char *)1;
    double v;

    errno = 7;
    v = strtod_l(buf, &end, (void *)1);
    if (bits(v) != 0x3ff8000000000000ULL || errno != 7
        || end != buf + 3 || end[-1] != '5')
        return 2;
    errno = 7;
    if (bits(strtod_l("1e309", 0, (void *)-1)) != 0x7ff0000000000000ULL
        || errno != 34)
        return 3;
    if (write(1, "ok\n", 3) != 3)
        return 4;
    return 0;
}
