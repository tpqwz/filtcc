#include <wctype.h>

/* Four bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    char name[4];
    char loc;

    name[0] = 'a';
    name[1] = 'l';
    name[2] = 'p';
    name[3] = 'h';
    (void)wctype_l(name, (locale_t)&loc);
    return 0;
}
