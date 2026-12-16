#include <pthread.h>

/* One byte cannot hold a mutex attribute. Returning here is the wrong outcome. */
int main(void)
{
    char buf[1];

    buf[0] = 0;
    (void)pthread_mutexattr_settype((pthread_mutexattr_t *)buf, 0);
    return 0;
}
