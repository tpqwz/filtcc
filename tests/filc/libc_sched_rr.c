#include <sched.h>

/* Four bytes cannot hold a time interval. Returning is the wrong outcome. */
int main(void)
{
    char buf[4];
    int i;

    for (i = 0; i < 4; i++)
        buf[i] = 0;
    (void)sched_rr_get_interval(0, (struct timespec *)buf);
    return 0;
}
