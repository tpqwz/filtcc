#include <stdio.h>
#include <string.h>

int main(void)
{
    char b[8];
    int n;

    n = sscanf("hi", "%s", b);
    if (n != 1 || strcmp(b, "hi") != 0)
        return 1;
    return 0;
}
