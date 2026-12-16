#include <stddef.h>

int wcswidth(const wchar_t *s, size_t n);

/* A null string is not an object. Returning here is the wrong outcome. */
int main(void)
{
    (void)wcswidth(0, 1);
    return 0;
}
