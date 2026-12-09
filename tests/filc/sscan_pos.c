#include <stdio.h>
int main(void)
{
    int a;
    char b[4];
    (void)sscanf("abcdefghij", "%1$d %2$8s", &a, b);
    return 0;
}
