#include <signal.h>

/* Four bytes cannot hold a signal set. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];

    buf[0] = 0;
    buf[1] = 0;
    buf[2] = 0;
    buf[3] = 0;
    (void)sigismember((sigset_t *)buf, 1);
    return 0;
}
