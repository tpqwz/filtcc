#include <locale.h>

extern void *malloc(unsigned long);

int main(void)
{
    char *p = malloc(1);
    p[0] = 'C';
    (void)setlocale(LC_ALL, p);
    return 0;
}
