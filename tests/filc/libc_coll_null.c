#include <string.h>

/* A null string is not an object. Returning here is the wrong outcome. */
int main(void)
{
    (void)strcoll_l(0, "a", 0);
    return 0;
}
