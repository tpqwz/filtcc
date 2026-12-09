#include <stdarg.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int vscan(const char *s, const char *fmt, ...)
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
    char *p;
    char *c;
    int n, v;
    int (*fn)(const char *, const char *, ...);
    p = (char *)1;
    n = sscanf("hello there", "%ms", &p);
    if (n != 1 || !p || strcmp(p, "hello") != 0)
        return 2;
    p[0] = 'H';
    if (strcmp(p, "Hello") != 0)
        return 3;
    free(p);
    n = sscanf("abc def", "%m[a-z]", &p);
    if (n != 1 || strcmp(p, "abc") != 0)
        return 4;
    free(p);
    n = sscanf("abcdef", "%3ms", &p);
    if (n != 1 || strcmp(p, "abc") != 0)
        return 5;
    free(p);
    c = 0;
    n = sscanf("Z", "%mc", &c);
    if (n != 1 || !c || c[0] != 'Z')
        return 6;
    free(c);
    p = (char *)1;
    v = 0;
    n = sscanf("zzz", "%d %ms", &v, &p);
    if (n != 0 || p != (char *)1)
        return 7;
    fn = sscanf;
    n = fn("xy", "%ms", &p);
    if (n != 1 || strcmp(p, "xy") != 0)
        return 8;
    free(p);
    /* %n is stored and is not an assignment, so it must not hide %m. */
    p = (char *)1;
    v = -1;
    n = sscanf("hi", "%n%ms", &v, &p);
    if (n != 1 || v != 0 || !p || strcmp(p, "hi") != 0)
        return 9;
    p[0] = 'H';
    if (strcmp(p, "Hi") != 0)
        return 10;
    free(p);
    v = -1;
    n = sscanf("yo", "%ms%n", &p, &v);
    if (n != 1 || v != 2 || strcmp(p, "yo") != 0)
        return 11;
    free(p);
    n = sscanf("ab", "%1$ms", &p);
    if (n != 1 || strcmp(p, "ab") != 0)
        return 12;
    free(p);
    v = -1;
    n = sscanf("zz", "%2$n%1$ms", &p, &v);
    if (n != 1 || v != 0 || strcmp(p, "zz") != 0)
        return 13;
    p[0] = 'Z';
    if (strcmp(p, "Zz") != 0)
        return 14;
    free(p);
    p = (char *)1;
    n = sscanf("", "%ms", &p);
    if (n != EOF || p != NULL)
        return 15;
    c = 0;
    n = sscanf("AB", "%2mc", &c);
    if (n != 1 || !c || c[0] != 'A' || c[1] != 'B')
        return 16;
    free(c);
    n = vscan("vw", "%ms", &p);
    if (n != 1 || strcmp(p, "vw") != 0)
        return 17;
    p[0] = 'V';
    if (strcmp(p, "Vw") != 0)
        return 18;
    free(p);
    return 0;
}
