#include <pthread.h>

/* Four bytes cannot hold a thread attribute. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];
    void *addr;
    size_t n;
    int i;

    for (i = 0; i < 4; i++)
        buf[i] = 0;
    addr = 0;
    n = 0;
    (void)pthread_attr_getstack((pthread_attr_t *)buf, &addr, &n);
    return 0;
}
