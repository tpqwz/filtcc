#include <locale.h>

int main(void)
{
    volatile char c;
    char *p = (char *)localeconv();

    c = p[96];
    (void)c;
    return 0;
}
