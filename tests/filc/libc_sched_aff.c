#include <sched.h>

int sched_getaffinity(int pid, unsigned long len, void *mask);

/* Four bytes cannot hold a 128-byte CPU mask. Returning is the wrong outcome. */
int main(void)
{
    char buf[4];
    int i;

    for (i = 0; i < 4; i++)
        buf[i] = 0;
    (void)sched_getaffinity(0, 128, buf);
    return 0;
}
