#include <string.h>

/* One byte cannot hold two copied bytes. Returning here is the wrong outcome. */
int main(void)
{
    char d[1];

    d[0] = 0;
    (void)strxfrm_l(d, "ab", 2, 0);
    return 0;
}
