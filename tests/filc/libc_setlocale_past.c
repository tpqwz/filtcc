#include <locale.h>

int main(void)
{
    char *s = setlocale(LC_ALL, 0);
    volatile char c;
    unsigned n = 0;

    while (s[n])
        n++;
    c = s[n + 1];
    (void)c;
    return 0;
}
