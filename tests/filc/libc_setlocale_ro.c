#include <locale.h>

int main(void)
{
    setlocale(LC_ALL, 0)[0] = 'x';
    return 0;
}
