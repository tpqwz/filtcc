#include <wchar.h>

int wcswidth(const wchar_t *s, size_t n);

/* One wide character cannot satisfy a count of two. Returning here is the wrong outcome. */
int main(void)
{
    wchar_t a[1];

    a[0] = L'A';
    (void)wcswidth(a, 2);
    return 0;
}
