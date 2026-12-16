#include <locale.h>
#include <wchar.h>

extern double wcstod_l(const wchar_t *, wchar_t **, locale_t);

/* One wide character and no NUL cannot be converted. Returning here is the wrong outcome. */
int main(void)
{
    wchar_t a[1];

    a[0] = L'1';
    (void)wcstod_l(a, 0, 0);
    return 0;
}
