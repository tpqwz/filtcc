#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

/* A returned variadic call must not leave a bind that the next frame
 * reuses. The live list is forwarded through a non-variadic wrapper. */
static void helper(const char *fmt, ...)
{
    va_list ap;
    char b[8];

    va_start(ap, fmt);
    (void)vsnprintf(b, sizeof b, fmt, ap);
    va_end(ap);
}

static int wrap(char *b, unsigned long n, const char *fmt, va_list ap)
{
    return (int)vsnprintf(b, n, fmt, ap);
}

static int forward(char *b, unsigned long n, const char *fmt, ...)
{
    va_list ap;
    int r;

    helper("%d", 1);
    va_start(ap, fmt);
    r = wrap(b, n, fmt, ap);
    va_end(ap);
    return r;
}

int main(void)
{
    char buf[8];

    if (forward(buf, sizeof buf, "%s", "hi") != 2 || strcmp(buf, "hi") != 0)
        return 2;
    if (write(1, "ok\n", 3) != 3)
        return 3;
    return 0;
}
