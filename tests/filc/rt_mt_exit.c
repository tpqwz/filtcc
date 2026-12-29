#include <pthread.h>
#include <stdlib.h>
#include <unistd.h>

void filc_collect(void);
unsigned long filc_freed_count(void);

enum { RET, EXIT, DETACH, CANCEL, DTOR, DTOR_MANY, RAW };

static pthread_key_t key;
static volatile int mode;
static volatile int ready;
static volatile int release;
static volatile int dtor_runs;
static volatile int live_phase;

static void garbage(void)
{
    int i;
    for (i = 0; i < 8; i++) {
        char *p = malloc(1024);
        if (!p)
            _exit(2);
        p[0] = 1;
        free(p);
    }
}

static void dtor(void *arg)
{
    dtor_runs++;
    garbage();
    if (mode == DTOR_MANY)
        pthread_setspecific(key, arg);
}

static void *worker(void *arg)
{
    int local[4];
    int *p = local;
    (void)arg;
    p[0] = 5;
    garbage();
    switch (mode) {
    case EXIT:
        pthread_exit(0);
        break;
    case DETACH:
        ready = 1;
        while (!release)
            usleep(100);
        break;
    case CANCEL:
        ready = 1;
        for (;;)
            usleep(1000);
        break;
    case DTOR:
    case DTOR_MANY:
        pthread_setspecific(key, (void *)1);
        break;
    case RAW:
        syscall(60, 0);
        break;
    }
    return p[0] == 5 ? 0 : (void *)1;
}

static void *holder(void *arg)
{
    int *keep = malloc(64);
    (void)arg;
    if (!keep)
        _exit(2);
    keep[3] = 77;
    live_phase = 1;
    while (live_phase == 1)
        usleep(200);
    if (keep[3] != 77)
        _exit(9);
    return 0;
}

static void scrub(void)
{
    volatile char buf[4096];
    int i;
    for (i = 0; i < 4096; i++)
        buf[i] = 0;
}

static void run(int m)
{
    pthread_t th;
    void *ret;
    unsigned long before;
    mode = m;
    ready = 0;
    release = 0;
    dtor_runs = 0;
    before = filc_freed_count();
    if (pthread_create(&th, 0, worker, 0) != 0)
        _exit(3);
    if (m == DETACH) {
        while (!ready)
            usleep(100);
        if (pthread_detach(th) != 0)
            _exit(4);
        release = 1;
        usleep(20000);
    } else {
        if (m == CANCEL) {
            while (!ready)
                usleep(100);
            if (pthread_cancel(th) != 0)
                _exit(4);
        }
        if (pthread_join(th, &ret) != 0)
            _exit(5);
        if (m == CANCEL ? ret != PTHREAD_CANCELED : ret != 0)
            _exit(6);
    }
    if ((m == DTOR || m == DTOR_MANY) && !dtor_runs)
        _exit(7);
    scrub();
    filc_collect();
    if (filc_freed_count() == before)
        _exit(10 + m);
}

static void *last(void *arg)
{
    (void)arg;
    while (!release)
        usleep(100);
    usleep(20000);
    run(RET);
    _exit(0);
    return 0;
}

/* The collector must still reclaim memory after threads have ended. */
int main(void)
{
    pthread_t th;
    int m, round;
    /* Start the runtime first so its exit hook runs before dtor. */
    filc_collect();
    if (pthread_key_create(&key, dtor) != 0)
        return 2;
    for (round = 0; round < 2; round++) {
        if (round) {
            if (pthread_create(&th, 0, holder, 0) != 0)
                return 3;
            while (live_phase == 0)
                usleep(100);
        }
        for (m = RET; m <= RAW; m++)
            run(m);
    }
    live_phase = 2;
    if (pthread_join(th, 0) != 0)
        return 5;
    /* The main thread can end first and leave another behind. */
    release = 0;
    if (pthread_create(&th, 0, last, 0) != 0)
        return 3;
    release = 1;
    pthread_exit(0);
    return 0;
}
