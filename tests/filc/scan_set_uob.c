#include <stdio.h>

int main(void)
{
    char b[3];
    (void)sscanf("hello", "%[a-z]", b);
    return 0;
}
