#include <wchar.h>

/* A count of zero still reads the source. Returning here is the wrong outcome. */
int main(void)
{
    wchar_t s[1];

    s[0] = L'a';
    (void)wcslcpy(0, s, 0);
    return 0;
}
