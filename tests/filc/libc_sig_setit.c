#include <sys/time.h>

/* Four bytes cannot hold a timer. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];

    buf[0] = 0;
    buf[1] = 0;
    buf[2] = 0;
    buf[3] = 0;
    (void)setitimer(0, (struct itimerval *)buf, 0);
    return 0;
}
