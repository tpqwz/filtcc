#include <string.h>
#include <wchar.h>

int main(void)
{
    wchar_t d[1];
    const char *p = "ab";
    mbstate_t st;

    memset(&st, 0, sizeof st);

    (void)mbsnrtowcs(d, &p, 2, 4, &st);
    return 0;
}
