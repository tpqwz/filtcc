#include <string.h>

/* One byte and no NUL cannot be collated. Returning here is the wrong outcome. */
int main(void)
{
    char a[1];

    a[0] = 'a';
    (void)strcoll_l(a, "a", 0);
    return 0;
}
