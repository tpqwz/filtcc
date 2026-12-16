#include <stdlib.h>

/* Two bytes cannot hold a canonical path. Returning here is the wrong outcome. */
int main(void)
{
    char tiny[2];

    realpath("/tmp", tiny);
    return 0;
}
