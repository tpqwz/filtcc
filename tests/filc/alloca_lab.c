#include <stdlib.h>

int main(void)
{
    int x = 1;
    void *p;
L:
    if (x == 2)
        return 0;
    p = alloca(16);
    if (!p)
        return 1;
    ((char *)p)[0] = 4;
    x = 2;
    goto L;
}
