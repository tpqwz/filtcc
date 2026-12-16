#include <stdlib.h>

/* Four bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    char value[4];

    value[0] = 'a';
    value[1] = 'b';
    value[2] = 'c';
    value[3] = 'd';
    (void)setenv("A", value, 1);
    return 0;
}
