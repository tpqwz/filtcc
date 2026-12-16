#include <wchar.h>

/* One wide character cannot hold a four-wide copy. Returning here is the wrong outcome. */
int main(void)
{
    wchar_t d[1];

    d[0] = 0;
    (void)wcslcpy(d, L"hello", 4);
    return 0;
}
