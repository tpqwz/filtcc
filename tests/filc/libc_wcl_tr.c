#include <wctype.h>

/* A null mapping name has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    char loc;

    (void)wctrans_l(0, (locale_t)&loc);
    return 0;
}
