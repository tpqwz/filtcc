#include <stdarg.h>
#include <stdio.h>

static int call_as(char **s, const char *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = vasprintf(s, fmt, ap);
    va_end(ap);
    return r;
}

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
    r = call_as(&s, fmt);
    (void)r;
    (void)s;
    return 0;
}
