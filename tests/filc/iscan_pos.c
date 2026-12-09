#include <stdio.h>
int main(void)
{
    int (*fn)(const char *, const char *, ...);
    int a;
    char b[4];
    fn = sscanf;
    (void)fn("abcdefghij", "%1$d %2$8s", &a, b);
    return 0;
}
