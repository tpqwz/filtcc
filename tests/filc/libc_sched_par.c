#include <sched.h>

/* One byte cannot hold a scheduling parameter. Returning is the wrong outcome. */
int main(void)
{
    char buf[1];

    buf[0] = 0;
    (void)sched_getparam(0, (struct sched_param *)buf);
    return 0;
}
