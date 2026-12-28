#define _GNU_SOURCE
#include <signal.h>

int filc_lock_masking(void);

static volatile int hits;

static void on_usr(int sig)
{
    (void)sig;
    hits++;
}

int main(void)
{
    if (filc_lock_masking())
        return 2;
    if (sigset(SIGUSR1, SIG_HOLD) == SIG_ERR || filc_lock_masking())
        return 3;
    if (sysv_signal(SIGUSR2, on_usr) == SIG_ERR || !filc_lock_masking())
        return 4;
    if (raise(SIGUSR2) != 0 || hits != 1)
        return 5;
    return 0;
}
