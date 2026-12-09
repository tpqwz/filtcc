#include <stdarg.h>
#include <stdio.h>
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
    int a;
    char b[4];
    (void)wrap("abcdefghij", "%1$d %2$8s", &a, b);
    return 0;
}
