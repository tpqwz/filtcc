#include <wchar.h>

/* A null wide string has no characters. Returning here is the wrong outcome. */
int main(void)
{
    wcscasecmp(0, L"a");
    return 0;
}
