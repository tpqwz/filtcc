#include <pthread.h>
#include <stdlib.h>

void filc_collect(void);

static volatile int stop;
static volatile int ready;

static int work(int n)
{
    int local = n;
    int *p = malloc(64);
    int r;
    if (!p)
        return -1;
    p[0] = local;
    p[15] = local;
    r = p[0] + p[15];
    free(p);
    return r;
}

static void *worker(void *arg)
{
    int i = 0;
    (void)arg;
    if (work(1) != 2)
        return (void *)1;
    ready++;
    while (!stop) {
        if (work(i & 255) != 2 * (i & 255))
            return (void *)1;
        i++;
    }
    return 0;
}

/* Collect while other threads are busy inside the runtime. */
int main(void)
{
    pthread_t th[3];
    void *ret;
    int i;
    int *keep = malloc(sizeof(int) * 8);
    if (!keep)
        return 2;
    keep[7] = 42;
    for (i = 0; i < 3; i++) {
        if (pthread_create(&th[i], 0, worker, 0) != 0)
            return 3;
        while (ready <= i)
            ;
    }
    for (i = 0; i < 30; i++) {
        if (work(i) != 2 * i)
            return 4;
        filc_collect();
        if (keep[7] != 42)
            return 5;
    }
    stop = 1;
    for (i = 0; i < 3; i++) {
        if (pthread_join(th[i], &ret) != 0 || ret)
            return 6;
    }
    free(keep);
    return 0;
}
