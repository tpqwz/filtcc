#include <stdarg.h>

static int g = 3;

static int fill(int *a, int *b, int *c)
{
    return *a + *b + *c;
}

static int take(int n, ...)
{
    va_list ap;
    int *p;
    va_start(ap, n);
    p = va_arg(ap, int *);
    va_end(ap);
    return *p;
}

/* A call frame must not inherit capabilities from the previous call
 * at the same depth. */
int main(void)
{
    if (fill(&g, &g, &g) != 9)
        return 2;
    take(0, (unsigned long)&g);
    return 0;
}
