#include <poll.h>

struct timespec {
    long tv_sec;
    long tv_nsec;
};

int ppoll(struct pollfd *fds, unsigned long nfds, const struct timespec *ts,
    const void *mask);

/* Four bytes cannot hold a timeout. Returning here is the wrong outcome. */
int main(void)
{
    char slot[4];

    slot[0] = 1;
    slot[1] = 2;
    slot[2] = 3;
    slot[3] = 4;
    (void)ppoll(0, 0, (struct timespec *)slot, 0);
    return 0;
}
