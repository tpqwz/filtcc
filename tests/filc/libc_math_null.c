#include <math.h>

int main(void)
{
    volatile double x = 1.0;
    int *p = 0;
    (void)frexp(x, p);
    return 0;
}
