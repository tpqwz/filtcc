#include <errno.h>
#include <poll.h>
#include <sys/select.h>
#include <unistd.h>

int ppoll(struct pollfd *fds, unsigned long nfds, const struct timespec *ts,
    const sigset_t *mask);

/* A timed readiness check with an empty signal mask. */
int main(void)
{
    int fds[2];
    struct pollfd p;
    struct timespec ts;
    fd_set rs;
    sigset_t mask;
    unsigned char *mb;
    char b;
    int i;
    int (*po)(struct pollfd *, unsigned long, const struct timespec *,
        const sigset_t *);
    int (*ps)(int, fd_set *, fd_set *, fd_set *, const struct timespec *,
        const sigset_t *);
    int n;

    mb = (unsigned char *)&mask;
    for (i = 0; i < (int)sizeof mask; i++)
        mb[i] = 0;
    fds[0] = -1;
    fds[1] = -1;
    if (pipe(fds) != 0 || fds[0] < 0 || fds[1] < 0)
        return 2;
    b = 'z';
    if (write(fds[1], &b, 1) != 1)
        return 3;
    p.fd = fds[0];
    p.events = POLLIN;
    p.revents = 0;
    ts.tv_sec = 0;
    ts.tv_nsec = 0;
    errno = 7;
    po = ppoll;
    n = po(&p, 1, &ts, &mask);
    if (n != 1 || (p.revents & POLLIN) == 0 || errno != 7)
        return 4;
    FD_ZERO(&rs);
    FD_SET(fds[0], &rs);
    ps = pselect;
    n = ps(fds[0] + 1, &rs, 0, 0, &ts, &mask);
    if (n != 1 || !FD_ISSET(fds[0], &rs) || errno != 7)
        return 5;
    b = 0;
    if (read(fds[0], &b, 1) != 1 || b != 'z')
        return 6;
    errno = 7;
    if (ppoll(0, 0, &ts, 0) != 0 || errno != 7)
        return 7;
    if (pselect(0, 0, 0, 0, &ts, 0) != 0 || errno != 7)
        return 8;
    if (close(fds[0]) != 0 || close(fds[1]) != 0)
        return 9;
    if (write(1, "ok\n", 3) != 3)
        return 10;
    return 0;
}
