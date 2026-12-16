#include <wctype.h>

/* A null property has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    char loc;

    (void)wctype_l(0, (locale_t)&loc);
    return 0;
}
