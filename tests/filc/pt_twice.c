#include <pthread.h>

static void *worker(void *arg)
{
    (void)arg;
    return 0;
}

int main(void)
{
    pthread_t t;
    if (pthread_create(&t, 0, worker, 0) != 0)
        return 2;
    if (pthread_join(t, 0) != 0)
        return 3;
    pthread_join(t, 0);
    return 0;
}
