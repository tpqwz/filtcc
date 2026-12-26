#include <stdio.h>
#include <wchar.h>

int main(void)
{
    wchar_t w[8];
    int n;

    n = sscanf("hello", "%ls", w);
    if (n != 1 || w[0] != L'h' || w[4] != L'o' || w[5] != 0)
        return 1;
    return 0;
}
