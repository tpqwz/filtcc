#include <errno.h>
#include <signal.h>
#include <unistd.h>

static int hits;

static void on_usr(int sig)
{
    (void)sig;
    hits++;
}

static void fill(void *p, int n, unsigned char v)
{
    unsigned char *b = p;
    int i;

    for (i = 0; i < n; i++)
        b[i] = v;
}

static unsigned long slot(const void *p)
{
    const unsigned char *b = p;
    unsigned long v = 0;
    int i;

    for (i = 0; i < 8; i++)
        v |= (unsigned long)b[i] << (8 * i);
    return v;
}

/* Install ignore and a handler, then block one signal through the thread mask. */
int main(void)
{
    struct sigaction sa;
    struct sigaction old;
    struct sigaction cur;
    sigset_t set;
    sigset_t saved;
    sigset_t mask;
    unsigned char *b;
    int (*act)(int, const struct sigaction *, struct sigaction *);
    int (*pm)(int, const sigset_t *, sigset_t *);

    act = sigaction;
    pm = pthread_sigmask;
    fill(&old, (int)sizeof old, 0x5a);
    errno = 7;
    if (act(SIGUSR1, 0, &old) != 0 || errno != 7)
        return 2;
    if (slot(&old.sa_handler) != 0)
        return 3;
    fill(&sa, (int)sizeof sa, 0);
    sa.sa_handler = SIG_IGN;
    errno = 7;
    if (act(SIGUSR1, &sa, 0) != 0 || errno != 7)
        return 4;
    fill(&cur, (int)sizeof cur, 0x5a);
    if (act(SIGUSR1, 0, &cur) != 0 || slot(&cur.sa_handler) != 1)
        return 5;
    fill(&sa, (int)sizeof sa, 0);
    sa.sa_handler = SIG_DFL;
    if (act(SIGUSR1, &sa, 0) != 0)
        return 6;
    fill(&sa, (int)sizeof sa, 0);
    sa.sa_handler = on_usr;
    errno = 7;
    if (act(SIGUSR1, &sa, 0) != 0 || errno != 7)
        return 7;
    fill(&cur, (int)sizeof cur, 0);
    if (act(SIGUSR1, 0, &cur) != 0 || slot(&cur.sa_handler) != (unsigned long)on_usr)
        return 8;
    if (hits != 0)
        return 9;
    fill(&sa, (int)sizeof sa, 0);
    sa.sa_handler = SIG_DFL;
    if (act(SIGUSR1, &sa, 0) != 0)
        return 10;
    errno = 7;
    if (act(0, 0, 0) != -1 || errno != 22)
        return 11;
    errno = 7;
    if (act(99, 0, 0) != -1 || errno != 22)
        return 12;
    fill(&saved, (int)sizeof saved, 0x5a);
    errno = 7;
    if (pm(SIG_BLOCK, 0, &saved) != 0 || errno != 7)
        return 13;
    b = (unsigned char *)&saved;
    if (b[0] != 0 || b[8] != 0x5a)
        return 14;
    if (sigemptyset(&set) != 0 || sigaddset(&set, SIGUSR1) != 0)
        return 15;
    errno = 7;
    if (pm(SIG_BLOCK, &set, 0) != 0 || errno != 7)
        return 16;
    fill(&mask, (int)sizeof mask, 0);
    if (pm(SIG_BLOCK, 0, &mask) != 0 || sigismember(&mask, SIGUSR1) != 1)
        return 17;
    if (pm(SIG_SETMASK, &saved, 0) != 0)
        return 18;
    errno = 7;
    if (pm(99, &set, 0) != 22 || errno != 7)
        return 19;
    if (write(1, "ok\n", 3) != 3)
        return 20;
    return 0;
}
