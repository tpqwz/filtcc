#include <pthread.h>
extern long write(int, const void *, unsigned long);

static unsigned long child_id;

static void *worker(void *arg)
{
    int *p = arg;
    child_id = pthread_self();
    if (*p != 7)
        return (void *)1;
    return (void *)7;
}

int main(void)
{
    pthread_t t;
    void *ret = 0;
    int n = 7;
    unsigned long self = pthread_self();
    char tiny = 0;
    if (pthread_create(&t, (const pthread_attr_t *)&tiny, worker, &n) != 0)
        return 2;
    if (pthread_join(t, &ret) != 0)
        return 3;
    if (ret != (void *)7 || child_id == 0 || child_id == self)
        return 4;
    if (write(1, "7", 1) != 1)
        return 5;
    return 0;
}
