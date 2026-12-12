#include <string.h>

int main(void)
{
    char *p = strerror(-1);
    p[32] = 1;
    return 0;
}
