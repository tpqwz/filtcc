#include <wchar.h>

/* Two wide characters are required. Returning here is the wrong outcome. */
int main(void)
{
    int a[1];

    a[0] = L'A';
    wcsncasecmp(a, L"Ab", 2);
    return 0;
}
