#include <stdio.h>
int main(void)
{
    char b[1];
    (void)sscanf("0x10", "%p", (void **)b);
    return 0;
}
