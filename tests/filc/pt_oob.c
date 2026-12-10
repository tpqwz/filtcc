#include <pthread.h>

static void *worker(void *arg)
{
    char buf[4];
    (void)arg;
    buf[4] = 'b';
    return 0;
}

int main(void)
{
    pthread_t t;
    if (pthread_create(&t, 0, worker, 0) != 0)
        return 2;
    pthread_join(t, 0);
    return 0;
}
