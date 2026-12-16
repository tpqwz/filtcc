#include <pthread.h>
#include <stdio.h>
#include <unistd.h>

struct hold {
    FILE *fp;
    volatile int ready;
    volatile int drop;
};

static void *worker(void *arg)
{
    struct hold *h = arg;

    flockfile(h->fp);
    h->ready = 1;
    while (!h->drop)
        ;
    funlockfile(h->fp);
    return 0;
}

int main(void)
{
    const char *path = "/tmp/filtcc-stdio-flock";
    struct hold h;
    pthread_t t;
    FILE *fp;
    unsigned long spins;

    fp = fopen(path, "w+");
    if (!fp)
        return 2;
    if (ftrylockfile(fp) != 0)
        return 3;
    flockfile(fp);
    if (ftrylockfile(fp) != 0)
        return 4;
    funlockfile(fp);
    funlockfile(fp);
    funlockfile(fp);
    if (ftrylockfile(fp) != 0)
        return 5;
    funlockfile(fp);

    h.fp = fp;
    h.ready = 0;
    h.drop = 0;
    if (pthread_create(&t, 0, worker, &h) != 0)
        return 6;
    spins = 0;
    while (!h.ready) {
        if (++spins > 100000000ul)
            return 7;
    }
    if (ftrylockfile(fp) == 0)
        return 8;
    h.drop = 1;
    if (pthread_join(t, 0) != 0)
        return 9;
    if (ftrylockfile(fp) != 0)
        return 10;
    funlockfile(fp);
    fclose(fp);
    remove(path);
    if (write(1, "ok\n", 3) != 3)
        return 11;
    return 0;
}
