#include <stdio.h>
int main(void)
{
    char b[8];
    (void)sscanf("abc", "%[a-z]", b);
    return 0;
}
