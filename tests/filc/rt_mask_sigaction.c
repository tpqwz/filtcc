#include <signal.h>
#include <string.h>

int filc_lock_masking(void);

static volatile int hits;

static void on_usr(int sig)
{
    int local = sig;
    if (local == SIGUSR1)
        hits++;
}

int main(void)
{
    struct sigaction act;
    int (*fn)(int, const struct sigaction *, struct sigaction *);

    memset(&act, 0, sizeof act);
    sigemptyset(&act.sa_mask);
    act.sa_handler = SIG_IGN;
    if (sigaction(SIGUSR1, &act, 0) != 0 || filc_lock_masking())
        return 2;
    /* A fault handler was never masked, so it leaves the fast path on. */
    act.sa_handler = on_usr;
    if (sigaction(SIGSEGV, &act, 0) != 0 || filc_lock_masking())
        return 3;
    act.sa_handler = SIG_DFL;
    if (sigaction(SIGSEGV, &act, 0) != 0)
        return 4;
    fn = sigaction;
    act.sa_handler = on_usr;
    if (fn(SIGUSR1, &act, 0) != 0 || !filc_lock_masking())
        return 5;
    if (raise(SIGUSR1) != 0 || hits != 1)
        return 6;
    return 0;
}
