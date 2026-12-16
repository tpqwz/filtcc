#include <stdlib.h>

/* Four bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    char s[4];

    s[0] = 'A';
    s[1] = '=';
    s[2] = 'b';
    s[3] = 'c';
    (void)putenv(s);
    return 0;
}
