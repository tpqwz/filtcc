#include <stdlib.h>

/* Four bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    char name[4];

    name[0] = 'A';
    name[1] = 'B';
    name[2] = 'C';
    name[3] = 'D';
    (void)setenv(name, "a", 1);
    return 0;
}
