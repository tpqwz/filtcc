#include <wchar.h>

int main(void)
{
    wchar_t w[2];
    (void)swscanf(L"hello", L"%ls", w);
    return 0;
}
