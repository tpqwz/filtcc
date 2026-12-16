#include <stdio.h>

/* Four format bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    char fmt[4];
    char *s;
    int r;

    fmt[0] = 'x';
    fmt[1] = 'x';
    fmt[2] = 'x';
    fmt[3] = 'x';
    s = 0;
    r = asprintf(&s, fmt);
    (void)r;
    (void)s;
    return 0;
}
