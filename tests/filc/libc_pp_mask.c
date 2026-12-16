#include <poll.h>

struct timespec {
    long tv_sec;
    long tv_nsec;
};

int ppoll(struct pollfd *fds, unsigned long nfds, const struct timespec *ts,
    const void *mask);

/* Four bytes cannot hold a signal mask. Returning here is the wrong outcome. */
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
    (void)ppoll(0, 0, &ts, slot);
    return 0;
}
