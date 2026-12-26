#include <stdio.h>
#include <string.h>

int main(void)
{
    char b[8];
    int n;

    n = sscanf("abc def", "%[a-z]", b);
    if (n != 1 || strcmp(b, "abc") != 0)
        return 1;
    return 0;
}
