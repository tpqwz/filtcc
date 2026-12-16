#include <sys/resource.h>

/* Four bytes cannot hold a usage record. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];
    int i;

    for (i = 0; i < 4; i++)
        buf[i] = 0;
    (void)getrusage(RUSAGE_SELF, (struct rusage *)buf);
    return 0;
}
