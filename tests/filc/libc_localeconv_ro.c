#include <locale.h>

int main(void)
{
    localeconv()->decimal_point[0] = 'x';
    return 0;
}
