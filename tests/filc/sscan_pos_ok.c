#include <stdarg.h>
#include <stdio.h>
#include <string.h>
static int wrap(const char *s, const char *fmt, ...)
{
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = vsscanf(s, fmt, ap);
    va_end(ap);
    return n;
}
int main(void)
{
    int a, b, n;
    char w[8];
    int (*fn)(const char *, const char *, ...);
    a = 0;
    b = 0;
    n = sscanf("9 8", "%2$d %1$d", &a, &b);
    if (n != 2 || a != 8 || b != 9)
        return 2;
    a = 0;
    n = sscanf("9 8", "%2$*d %1$d", &a);
    if (n != 1 || a != 8)
        return 3;
    n = sscanf("abcdef", "%1$3s", w);
    if (n != 1 || strcmp(w, "abc") != 0)
        return 4;
    a = 0;
    b = 0;
    n = wrap("9 8", "%2$d %1$d", &a, &b);
    if (n != 2 || a != 8 || b != 9)
        return 5;
    fn = sscanf;
    a = 0;
    b = 0;
    n = fn("9 8", "%2$d %1$d", &a, &b);
    if (n != 2 || a != 8 || b != 9)
        return 6;
    return 0;
}
