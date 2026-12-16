#include <wchar.h>

/* The destination has no wide NUL inside the count. Returning here is the wrong outcome. */
int main(void)
{
    wchar_t d[1];

    d[0] = L'x';
    (void)wcslcat(d, L"Z", 4);
    return 0;
}
