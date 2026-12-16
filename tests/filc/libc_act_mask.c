#include <signal.h>

/* Four bytes cannot hold a signal mask. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];

    buf[0] = 0;
    buf[1] = 0;
    buf[2] = 0;
    buf[3] = 0;
    (void)pthread_sigmask(0, (sigset_t *)buf, 0);
    return 0;
}
