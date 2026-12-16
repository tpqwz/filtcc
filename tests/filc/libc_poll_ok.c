#include <errno.h>
#include <poll.h>
#include <sys/select.h>
#include <unistd.h>

/* A pipe, a readiness check, and a zero count that does not wait. */
int main(void)
{
    int fds[2];
    struct pollfd p;
    fd_set rs;
    struct timeval tv;
    char b;
    int (*pp)(int *);
    int (*po)(struct pollfd *, nfds_t, int);
    int n;

    fds[0] = -1;
    fds[1] = -1;
    pp = pipe;
    if (pp(fds) != 0 || fds[0] < 0 || fds[1] < 0 || fds[0] == fds[1])
        return 3;
    b = 'z';
    if (write(fds[1], &b, 1) != 1)
        return 4;
    p.fd = fds[0];
    p.events = POLLIN;
    p.revents = 0;
    errno = 7;
    po = poll;
    n = po(&p, 1, 0);
    if (n != 1 || (p.revents & POLLIN) == 0 || errno != 7)
        return 5;
    FD_ZERO(&rs);
    FD_SET(fds[0], &rs);
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    n = select(fds[0] + 1, &rs, 0, 0, &tv);
    if (n != 1 || !FD_ISSET(fds[0], &rs) || errno != 7)
        return 6;
    b = 0;
    if (read(fds[0], &b, 1) != 1 || b != 'z')
        return 7;
    p.fd = fds[0];
    p.events = POLLIN;
    p.revents = 99;
    if (poll(&p, 1, 0) != 0 || p.revents != 0)
        return 8;
    errno = 7;
    if (poll(0, 0, 0) != 0 || errno != 7)
        return 9;
    tv.tv_sec = 0;
    tv.tv_usec = 0;
    if (select(0, 0, 0, 0, &tv) != 0 || errno != 7)
        return 10;
    if (close(fds[0]) != 0 || close(fds[1]) != 0)
        return 11;
    if (write(1, "ok\n", 3) != 3)
        return 12;
    return 0;
}
