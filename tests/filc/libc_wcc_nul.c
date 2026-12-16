#include <wchar.h>

/* One wide character and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    int a[1];

    a[0] = L'A';
    wcscasecmp(a, L"zzz");
    return 0;
}
