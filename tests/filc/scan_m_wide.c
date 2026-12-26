#include <stdio.h>
#include <stdlib.h>
#include <wchar.h>

int main(void)
{
    wchar_t *p;
    int n;

    p = 0;
    n = sscanf("hi", "%mls", &p);
    if (n != 1 || !p || p[0] != L'h' || p[1] != L'i' || p[2] != 0)
        return 1;
    p[0] = L'H';
    if (p[0] != L'H')
        return 2;
    free(p);
    return 0;
}
