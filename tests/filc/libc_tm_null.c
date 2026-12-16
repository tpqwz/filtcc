#include <time.h>

/* A null timespec has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    clock_gettime(CLOCK_REALTIME, 0);
    return 0;
}
