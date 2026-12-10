#include <pthread.h>
extern long write(int, const void *, unsigned long);

static int count;
static char mu[16];

static void *worker(void *arg)
{
    int i;
    (void)arg;
    for (i = 0; i < 2000; i++) {
        pthread_mutex_lock((pthread_mutex_t *)mu);
        count++;
        pthread_mutex_unlock((pthread_mutex_t *)mu);
    }
    return 0;
}

int main(void)
{
    pthread_t a, b;
    if (pthread_mutex_init((pthread_mutex_t *)mu, 0) != 0)
        return 2;
    if (pthread_create(&a, 0, worker, 0) != 0)
        return 3;
    if (pthread_create(&b, 0, worker, 0) != 0)
        return 4;
    if (pthread_join(a, 0) != 0 || pthread_join(b, 0) != 0)
        return 5;
    if (count != 4000)
        return 6;
    if (write(1, "ok", 2) != 2)
        return 7;
    return 0;
}
