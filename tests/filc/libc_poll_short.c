#include <poll.h>

/* Four bytes cannot hold one poll entry. Returning here is the wrong outcome. */
int main(void)
{
    char slot[4];

    slot[0] = 1;
    slot[1] = 2;
    slot[2] = 3;
    slot[3] = 4;
    (void)poll((struct pollfd *)slot, 1, 0);
    return 0;
}
