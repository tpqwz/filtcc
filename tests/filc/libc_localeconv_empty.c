#include <locale.h>

int main(void)
{
    volatile char c = localeconv()->thousands_sep[1];
    (void)c;
    return 0;
}
