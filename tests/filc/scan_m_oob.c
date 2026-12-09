#include <stdio.h>
int main(void)
{
    char b[1];
    (void)sscanf("hello", "%ms", (char **)b);
    return 0;
}
