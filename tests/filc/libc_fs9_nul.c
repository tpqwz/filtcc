#include <stdlib.h>

/* Four template bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    char path[4];

    path[0] = 'X';
    path[1] = 'X';
    path[2] = 'X';
    path[3] = 'X';
    mkstemp(path);
    return 0;
}
