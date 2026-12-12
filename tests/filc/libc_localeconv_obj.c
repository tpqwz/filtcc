#include <locale.h>

int main(void)
{
    localeconv()->frac_digits = 1;
    return 0;
}
