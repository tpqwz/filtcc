#include <sys/uio.h>
#include <unistd.h>

/* Four bytes cannot hold one vector entry. Returning here is the wrong outcome. */
int main(void)
{
    char slot[4];

    slot[0] = 1;
    slot[1] = 2;
    slot[2] = 3;
    slot[3] = 4;
    (void)readv(-1, (struct iovec *)slot, 1);
    return 0;
}
