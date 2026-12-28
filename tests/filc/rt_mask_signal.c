#include <signal.h>
#include <stdlib.h>
#include <sys/time.h>

int filc_lock_masking(void);

static volatile int hits;
static volatile int bad;

static void on_alarm(int sig)
{
    int local = sig;
    char *p = malloc(24);
    if (!p) {
        bad = 1;
        return;
    }
    p[0] = (char)local;
    p[23] = 1;
    if (p[0] != (char)SIGALRM)
        bad = 1;
    free(p);
    hits++;
}

/* signal() handlers turn on lock masking and may use the runtime. */
int main(void)
{
    struct itimerval it;
    sigset_t cur;
    void (*prev)(int);
    long i;

    if (filc_lock_masking())
        return 2;
    if (signal(SIGUSR1, SIG_IGN) == SIG_ERR || filc_lock_masking())
        return 3;
    if (signal(SIGUSR1, SIG_DFL) != SIG_IGN || filc_lock_masking())
        return 4;
    prev = signal(SIGALRM, on_alarm);
    if (prev == SIG_ERR || !filc_lock_masking())
        return 5;
    if (signal(SIGALRM, on_alarm) != on_alarm)
        return 6;

    it.it_interval.tv_sec = 0;
    it.it_interval.tv_usec = 200;
    it.it_value.tv_sec = 0;
    it.it_value.tv_usec = 200;
    if (setitimer(ITIMER_REAL, &it, 0) != 0)
        return 7;
    for (i = 0; hits < 20 && i < 50000000L; i++) {
        char *p = malloc(40);
        int *q = malloc(sizeof(int));
        if (!p || !q)
            return 8;
        p[0] = 1;
        *q = (int)i;
        if (p[0] != 1 || *q != (int)i)
            return 9;
        free(p);
        free(q);
    }
    it.it_interval.tv_usec = 0;
    it.it_value.tv_usec = 0;
    if (setitimer(ITIMER_REAL, &it, 0) != 0)
        return 10;
    if (hits < 20 || bad)
        return 11;
    /* The lock restores the caller's mask. */
    if (sigprocmask(SIG_BLOCK, 0, &cur) != 0 || sigismember(&cur, SIGALRM))
        return 12;
    return 0;
}
