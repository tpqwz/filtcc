#include <pthread.h>

/* One byte cannot hold a once control. Returning here is the wrong outcome. */
int main(void)
{
    char buf[1];

    buf[0] = 0;
    (void)pthread_once((pthread_once_t *)buf, 0);
    return 0;
}
