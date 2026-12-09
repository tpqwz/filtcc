#include <poll.h>
#include <signal.h>
#include <time.h>
int ppoll(struct pollfd *fds, nfds_t nfds, const struct timespec *ts,
    const sigset_t *mask);
int main(void)
{
    char b[8];
    struct timespec ts;
    ts.tv_sec = 0;
    ts.tv_nsec = 0;
    (void)ppoll(0, 0, &ts, (sigset_t *)b);
    return 0;
}
