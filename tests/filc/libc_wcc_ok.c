#include <unistd.h>
#include <wchar.h>

/* C-locale wide case fold. The locale pointer is one byte and is not loaded. */
int main(void)
{
    int tiny[1];
    int hi[2];
    int lo[2];
    char loc;
    int (*sc)(const wchar_t *, const wchar_t *);
    int (*sn)(const wchar_t *, const wchar_t *, unsigned long);
    locale_t lp;

    lp = (locale_t)&loc;
    if (wcscasecmp(L"AbC", L"abd") != -1)
        return 3;
    if (wcscasecmp(L"AbC", L"abc") != 0)
        return 4;
    if (wcscasecmp(L"ab", L"abc") != -L'c')
        return 5;
    if (wcscasecmp(L"abc", L"ab") != L'c')
        return 6;
    if (wcscasecmp(L"", L"") != 0 || wcscasecmp(L"", L"a") != -L'a')
        return 7;
    tiny[0] = L'A';
    if (wcsncasecmp(tiny, L"zz", 0) != 0)
        return 8;
    if (wcsncasecmp(L"AbZ", L"abc", 2) != 0)
        return 9;
    if (wcsncasecmp(L"AbZ", L"abc", 3) != (L'z' - L'c'))
        return 10;
    if (wcsncasecmp(L"ab", L"abc", 3) != -L'c')
        return 11;
    hi[0] = 0xc1;
    hi[1] = 0;
    lo[0] = 0xe1;
    lo[1] = 0;
    if (wcscasecmp(hi, lo) != (int)(0xc1 - 0xe1))
        return 12;
    if (wcscasecmp_l(L"AbC", L"abc", lp) != 0)
        return 13;
    if (wcsncasecmp_l(L"AbZ", L"abc", 2, lp) != 0)
        return 14;
    if (wcsncasecmp_l(tiny, L"zz", 0, lp) != 0)
        return 15;
    if (wcscasecmp_l(L"AbC", L"abd", lp) != -1)
        return 16;
    sc = wcscasecmp;
    if (sc(L"Hi", L"hi") != 0 || sc(L"Hi", L"hj") != -1)
        return 17;
    sn = wcsncasecmp;
    if (sn(L"AbZ", L"abc", 2) != 0)
        return 18;
    if (write(1, "ok\n", 3) != 3)
        return 19;
    return 0;
}
