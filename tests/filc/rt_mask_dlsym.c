#define _GNU_SOURCE
#include <dlfcn.h>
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
    void (*(*fn)(int, void (*)(int)))(int);
    if (!dlsym(RTLD_DEFAULT, "rand") || filc_lock_masking())
        return 2;
    fn = dlsym(RTLD_DEFAULT, "signal");
    if (!fn || !filc_lock_masking())
        return 3;
    if (fn(SIGUSR1, on_usr) == SIG_ERR)
        return 4;
    if (raise(SIGUSR1) != 0 || hits != 1)
        return 5;
    return 0;
}
