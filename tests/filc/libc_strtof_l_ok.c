#include <errno.h>
#include <unistd.h>

extern float strtof_l(const char *, char **, void *);

static unsigned bits(float x)
{
    union { float x; unsigned u; } u;
    u.x = x;
    return u.u;
}

int main(void)
{
    char *end = (char *)1;
    float v;

    errno = 7;
    v = strtof_l("1.0000001788139343", &end, (void *)1);
    if (bits(v) != 0x3f800001u || errno != 7 || end[0] != 0)
        return 2;
    errno = 7;
    if (bits(strtof_l("1e39", 0, (void *)-1)) != 0x7f800000u || errno != 34)
        return 3;
    if (write(1, "ok\n", 3) != 3)
        return 4;
    return 0;
}
