#include <poll.h>

/* The count does not fit in a byte length. Returning here is the wrong outcome. */
int main(void)
{
    struct pollfd p;

    p.fd = -1;
    p.events = 0;
    p.revents = 0;
    (void)poll(&p, (nfds_t)-1 / 8 + 1, 0);
    return 0;
}
