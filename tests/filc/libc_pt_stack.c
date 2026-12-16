#include <pthread.h>

int pthread_getattr_np(pthread_t th, pthread_attr_t *attr);

/* Four bytes cannot hold a thread attribute. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];
    int i;

    for (i = 0; i < 4; i++)
        buf[i] = 0;
    (void)pthread_getattr_np(0, (pthread_attr_t *)buf);
    return 0;
}
