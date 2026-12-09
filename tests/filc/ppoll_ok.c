#include <poll.h>
#include <signal.h>
#include <time.h>
#include <unistd.h>
int ppoll(struct pollfd *fds, nfds_t nfds, const struct timespec *ts,
    const sigset_t *mask);
int main(void)
{
    struct timespec ts;
    sigset_t set;
    struct pollfd p;
    int fds[2];
    int n;
    int (*fn)(struct pollfd *, nfds_t, const struct timespec *,
        const sigset_t *);
    ts.tv_sec = 0;
    ts.tv_nsec = 0;
    sigemptyset(&set);
    n = ppoll(0, 0, &ts, &set);
    if (n != 0)
        return 2;
    n = ppoll(0, 0, &ts, 0);
    if (n != 0)
        return 3;
    if (pipe(fds) != 0)
        return 4;
    p.fd = fds[0];
    p.events = POLLIN;
    p.revents = 0;
    n = ppoll(&p, 1, &ts, &set);
    close(fds[0]);
    close(fds[1]);
    if (n != 0 || p.revents != 0)
        return 5;
    fn = ppoll;
    n = fn(0, 0, &ts, 0);
    if (n != 0)
        return 6;
    return 0;
}
