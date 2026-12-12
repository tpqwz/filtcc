#include <locale.h>

int main(void)
{
    if (!setlocale(LC_ALL, "C"))
        return 2;
    if (!setlocale(LC_ALL, "C.UTF-8"))
        return 3;
    return 0;
}
