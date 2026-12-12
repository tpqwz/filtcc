#include <locale.h>

int main(void)
{
    char *s = localeconv()->decimal_point;
    volatile char c;
    unsigned n = 0;

    while (s[n])
        n++;
    c = s[n + 1];
    (void)c;
    return 0;
}
