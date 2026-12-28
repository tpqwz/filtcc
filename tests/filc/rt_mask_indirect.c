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
    void (*(*fn)(int, void (*)(int)))(int) = signal;
    if (filc_lock_masking())
        return 2;
    if (fn(SIGUSR2, on_usr) == SIG_ERR || !filc_lock_masking())
        return 3;
    if (raise(SIGUSR2) != 0 || hits != 1)
        return 4;
    return 0;
}
