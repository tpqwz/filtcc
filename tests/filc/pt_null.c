#include <pthread.h>

static void *worker(void *arg)
{
    (void)arg;
    return 0;
}

int main(void)
{
    pthread_create(0, 0, worker, 0);
    return 0;
}
