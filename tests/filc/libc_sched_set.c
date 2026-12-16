#include <sched.h>

int sched_setaffinity(int pid, unsigned long len, const void *mask);

/* Four bytes cannot hold a 128-byte CPU mask. Returning is the wrong outcome. */
int main(void)
{
    char buf[4];
    int i;

    for (i = 0; i < 4; i++)
        buf[i] = 0;
    (void)sched_setaffinity(0, 128, buf);
    return 0;
}
