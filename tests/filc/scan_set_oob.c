#include <stdio.h>
int main(void)
{
    char b[4];
    (void)sscanf("abcdefghij", "%8[a-z]", b);
    return 0;
}
