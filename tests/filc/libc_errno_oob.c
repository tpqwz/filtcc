#include <errno.h>

int main(void)
{
    char *p = (char *)__errno_location();
    p[4] = 1;
    return 0;
}
