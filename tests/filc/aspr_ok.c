#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
int asprintf(char **strp, const char *fmt, ...);
int vasprintf(char **strp, const char *fmt, va_list ap);
static int vasp(char **strp, const char *fmt, ...)
{
    va_list ap;
    int n;
    va_start(ap, fmt);
    n = vasprintf(strp, fmt, ap);
    va_end(ap);
    return n;
}
int main(void)
{
    char *p;
    int n, k;
    int (*fn)(char **, const char *, ...);
    n = asprintf(&p, "hello %s", "there");
    if (n != 11 || !p || strcmp(p, "hello there") != 0)
        return 2;
    p[0] = 'H';
    if (strcmp(p, "Hello there") != 0)
        return 3;
    free(p);
    n = asprintf(&p, "");
    if (n != 0 || !p || p[0] != 0)
        return 4;
    free(p);
    n = asprintf(&p, "%2$s-%1$d", 3, "ok");
    if (n != 4 || strcmp(p, "ok-3") != 0)
        return 5;
    free(p);
    k = -1;
    n = asprintf(&p, "ab%n", &k);
    if (n != 2 || k != 2 || strcmp(p, "ab") != 0)
        return 6;
    free(p);
    n = vasp(&p, "v%s", "a");
    if (n != 2 || strcmp(p, "va") != 0)
        return 7;
    p[0] = 'V';
    if (strcmp(p, "Va") != 0)
        return 8;
    free(p);
    fn = asprintf;
    n = fn(&p, "xy");
    if (n != 2 || strcmp(p, "xy") != 0)
        return 9;
    p[0] = 'X';
    if (strcmp(p, "Xy") != 0)
        return 10;
    free(p);
    return 0;
}
