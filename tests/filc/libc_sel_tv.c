#include <sys/select.h>

/* Four bytes cannot hold a timeout. Returning here is the wrong outcome. */
int main(void)
{
    char slot[4];

    slot[0] = 1;
    slot[1] = 2;
    slot[2] = 3;
    slot[3] = 4;
    (void)select(0, 0, 0, 0, (struct timeval *)slot);
    return 0;
}
