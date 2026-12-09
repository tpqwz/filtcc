#include <stdio.h>
#include <string.h>
int main(void)
{
    char w[8];
    void *p;
    int n, v;
    int (*fn)(const char *, const char *, ...);
    n = sscanf("abc def", "%3[a-z]", w);
    if (n != 1 || strcmp(w, "abc") != 0)
        return 2;
    n = sscanf("abc def", "%3[^ ]", w);
    if (n != 1 || strcmp(w, "abc") != 0)
        return 3;
    n = sscanf("]9", "%2[]]%d", w, &v);
    if (n != 2 || strcmp(w, "]") != 0 || v != 9)
        return 4;
    p = 0;
    n = sscanf("0x10", "%p", &p);
    if (n != 1 || p != (void *)0x10)
        return 5;
    fn = sscanf;
    p = 0;
    n = fn("0x20", "%1$p", &p);
    if (n != 1 || p != (void *)0x20)
        return 6;
    n = fn("abcdef", "%1$3[a-z]", w);
    if (n != 1 || strcmp(w, "abc") != 0)
        return 7;
    return 0;
}
