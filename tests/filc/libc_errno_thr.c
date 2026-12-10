#include <errno.h>
#include <pthread.h>
#include <unistd.h>

static void *worker(void *arg)
{
    (void)arg;
    if (errno != 0)
        return (void *)1;
    errno = 4;
    if (errno != 4)
        return (void *)2;
    return (void *)7;
}

int main(void)
{
    pthread_t t;
    void *ret = 0;
    char tiny = 0;
    errno = 3;
    if (pthread_create(&t, (const pthread_attr_t *)&tiny, worker, 0) != 0)
        return 2;
    if (pthread_join(t, &ret) != 0)
        return 3;
    if (ret != (void *)7 || errno != 3)
        return 4;
    if (write(1, "ok\n", 3) != 3)
        return 5;
    return 0;
}
