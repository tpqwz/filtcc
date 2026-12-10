#include <pthread.h>

static void *worker(void *arg)
{
    (void)arg;
    return (void *)7;
}

int main(void)
{
    pthread_t t;
    char b[4];
    if (pthread_create(&t, 0, worker, 0) != 0)
        return 2;
    pthread_join(t, (void **)b);
    return 0;
}
