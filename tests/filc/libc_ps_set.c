#include <sys/select.h>

/* Four bytes cannot hold a descriptor set. Returning here is the wrong outcome. */
int main(void)
{
    struct timespec ts;
    char slot[4];

    ts.tv_sec = 0;
    ts.tv_nsec = 0;
    slot[0] = 1;
    slot[1] = 2;
    slot[2] = 3;
    slot[3] = 4;
    (void)pselect(1, (fd_set *)slot, 0, 0, &ts, 0);
    return 0;
}
