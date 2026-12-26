#include <string.h>
#include <wchar.h>

int main(void)
{
    int (*fn)(const wchar_t *, const wchar_t *, ...);
    char b[8];
    int n;

    fn = swscanf;
    n = fn(L"hi", L"%s", b);
    if (n != 1 || strcmp(b, "hi") != 0)
        return 1;
    return 0;
}
