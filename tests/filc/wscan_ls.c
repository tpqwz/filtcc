#include <wchar.h>

int main(void)
{
    wchar_t w[8];
    int n;

    n = swscanf(L"hi", L"%ls", w);
    if (n != 1 || w[0] != L'h' || w[1] != L'i' || w[2] != 0)
        return 1;
    return 0;
}
