#include <locale.h>
#include <wchar.h>

extern long double wcstold_l(const wchar_t *, wchar_t **, locale_t);

/* Four bytes cannot hold an end pointer. Returning here is the wrong outcome. */
int main(void)
{
    char b[4];
    int i;

    for (i = 0; i < 4; i++)
        b[i] = 0;
    (void)wcstold_l(L"1", (wchar_t **)b, 0);
    return 0;
}
