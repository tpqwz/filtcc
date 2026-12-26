#include <string.h>
#include <wchar.h>

int main(void)
{
    char b[8];
    int n;

    n = swscanf(L"hi", L"%s", b);
    if (n != 1 || strcmp(b, "hi") != 0)
        return 1;
    return 0;
}
