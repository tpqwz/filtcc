#include <pthread.h>
#include <stdlib.h>

static int bad[4];
static volatile int done[4];

static void *worker(void *arg)
{
    int *slot = arg;
    int i;
    for (i = 0; i < 3000; i++) {
        int local = i;
        int *p = malloc(32);
        int **q = malloc(sizeof(int *));
        if (!p || !q) {
            *slot = 1;
            break;
        }
        p[0] = local;
        p[7] = local + 1;
        *q = p;
        if ((*q)[0] != i || (*q)[7] != i + 1)
            *slot = 1;
        free(q);
        free(p);
    }
    done[slot - bad] = 1;
    /* Stay alive until every worker is finished. */
    while (!(done[0] && done[1] && done[2] && done[3]))
        ;
    return 0;
}

/* Threads contend for the runtime lock while allocating. */
int main(void)
{
    pthread_t a, b, c;
    int i;
    if (pthread_create(&a, 0, worker, &bad[0]) != 0
        || pthread_create(&b, 0, worker, &bad[1]) != 0
        || pthread_create(&c, 0, worker, &bad[2]) != 0)
        return 2;
    worker(&bad[3]);
    if (pthread_join(a, 0) != 0 || pthread_join(b, 0) != 0
        || pthread_join(c, 0) != 0)
        return 3;
    for (i = 0; i < 4; i++)
        if (bad[i])
            return 4;
    return 0;
}
