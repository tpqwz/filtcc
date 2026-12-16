#include <locale.h>
#include <wchar.h>

extern float wcstof_l(const wchar_t *, wchar_t **, locale_t);

/* A null subject is not an object. Returning here is the wrong outcome. */
int main(void)
{
    (void)wcstof_l(0, 0, 0);
    return 0;
}
