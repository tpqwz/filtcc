#include <wchar.h>

/* A null right-hand string has no characters. Returning here is the wrong outcome. */
int main(void)
{
    wcscasecmp(L"a", 0);
    return 0;
}
