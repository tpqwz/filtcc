#include <poll.h>

struct timespec {
    long tv_sec;
    long tv_nsec;
};

int ppoll(struct pollfd *fds, unsigned long nfds, const struct timespec *ts,
    const void *mask);

/* A null list has no entries. Returning here is the wrong outcome. */
int main(void)
{
    (void)ppoll(0, 1, 0, 0);
    return 0;
}
