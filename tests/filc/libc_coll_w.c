#include <wchar.h>

/* One wide character and no NUL cannot be collated. Returning here is the wrong outcome. */
int main(void)
{
    wchar_t a[1];

    a[0] = L'a';
    (void)wcscoll_l(a, L"a", 0);
    return 0;
}
