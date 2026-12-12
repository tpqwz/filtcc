#include <locale.h>

int main(void)
{
    struct lconv *p;

    if (!setlocale(LC_ALL, "C.UTF-8"))
        return 2;
    p = localeconv();
    if (!p)
        return 3;
    return 0;
}
