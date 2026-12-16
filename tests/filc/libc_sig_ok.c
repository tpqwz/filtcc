#include <errno.h>
#include <signal.h>
#include <sys/time.h>
#include <unistd.h>

int __libc_current_sigrtmin(void);
char *strsignal(int sig);

static void fill(void *p, int n, unsigned char v)
{
    unsigned char *b = p;
    int i;

    for (i = 0; i < n; i++)
        b[i] = v;
}

/* Block a signal, read the mask back, and arm a timer that is then cleared. */
int main(void)
{
    sigset_t set;
    sigset_t old;
    sigset_t pend;
    stack_t ss;
    struct itimerval it;
    struct itimerval got;
    unsigned char *b;
    char *text;
    int (*ism)(const sigset_t *, int);
    int (*pm)(int, const sigset_t *, sigset_t *);
    int (*st)(int, const struct itimerval *, struct itimerval *);
    int (*alt)(const stack_t *, stack_t *);
    char *(*sg)(int);
    int i;

    ism = sigismember;
    pm = sigprocmask;
    st = setitimer;
    alt = sigaltstack;
    sg = strsignal;
    fill(&set, (int)sizeof set, 0x5a);
    errno = 7;
    if (sigemptyset(&set) != 0 || errno != 7)
        return 2;
    b = (unsigned char *)&set;
    for (i = 0; i < (int)sizeof set; i++) {
        if (b[i] != 0)
            return 3;
    }
    errno = 7;
    if (sigaddset(&set, SIGUSR1) != 0 || errno != 7)
        return 4;
    if (ism(&set, SIGUSR1) != 1 || ism(&set, SIGUSR2) != 0)
        return 5;
    errno = 7;
    if (sigdelset(&set, SIGUSR1) != 0 || ism(&set, SIGUSR1) != 0 || errno != 7)
        return 6;
    errno = 7;
    if (sigaddset(&set, 0) != -1 || errno != 22)
        return 7;
    errno = 7;
    if (ism(&set, 65) != -1 || errno != 22)
        return 8;
    errno = 7;
    if (sigfillset(&set) != 0 || errno != 7)
        return 9;
    if (ism(&set, 1) != 1 || ism(&set, 64) != 1 || b[8] != 0)
        return 10;
    fill(&old, (int)sizeof old, 0x5a);
    errno = 7;
    if (pm(SIG_BLOCK, 0, &old) != 0 || errno != 7)
        return 11;
    b = (unsigned char *)&old;
    if (b[0] != 0 || b[8] != 0x5a)
        return 12;
    if (sigemptyset(&set) != 0 || sigaddset(&set, SIGUSR1) != 0)
        return 13;
    errno = 7;
    if (pm(SIG_BLOCK, &set, 0) != 0 || errno != 7)
        return 14;
    fill(&pend, (int)sizeof pend, 0x5a);
    errno = 7;
    if (sigpending(&pend) != 0 || errno != 7)
        return 15;
    b = (unsigned char *)&pend;
    if (b[0] != 0 || b[8] != 0x5a)
        return 16;
    fill(&old, (int)sizeof old, 0);
    if (pm(SIG_BLOCK, 0, &old) != 0 || ism(&old, SIGUSR1) != 1)
        return 17;
    if (sigemptyset(&set) != 0 || pm(SIG_SETMASK, &set, 0) != 0)
        return 18;
    errno = 7;
    if (pm(99, &set, 0) != -1 || errno != 22)
        return 19;
    fill(&ss, (int)sizeof ss, 0x3c);
    errno = 7;
    if (alt(0, &ss) != 0 || errno != 7 || ss.ss_flags != 2)
        return 20;
    fill(&it, (int)sizeof it, 0);
    it.it_value.tv_sec = 3600;
    errno = 7;
    if (st(ITIMER_REAL, &it, 0) != 0 || errno != 7)
        return 21;
    fill(&got, (int)sizeof got, 0x7f);
    if (getitimer(ITIMER_REAL, &got) != 0 || got.it_value.tv_sec < 3500)
        return 22;
    fill(&it, (int)sizeof it, 0);
    if (st(ITIMER_REAL, &it, 0) != 0)
        return 23;
    if (getitimer(ITIMER_REAL, &got) != 0 || got.it_value.tv_sec != 0
        || got.it_value.tv_usec != 0)
        return 24;
    errno = 7;
    if (st(99, &it, 0) != -1 || errno != 22)
        return 25;
    text = sg(2);
    if (!text || text[0] != 'I' || text[1] != 'n' || text[2] != 't'
        || text[3] != 'e' || text[4] != 'r' || text[5] != 'r'
        || text[6] != 'u' || text[7] != 'p' || text[8] != 't'
        || text[9] != 0)
        return 26;
    text = strsignal(0);
    if (!text || text[0] != 'U' || text[15] != '0' || text[16] != 0)
        return 27;
    text = strsignal(99);
    if (!text || text[15] != '9' || text[16] != '9' || text[17] != 0)
        return 28;
    if (__libc_current_sigrtmin() != 34)
        return 29;
    if (write(1, "ok\n", 3) != 3)
        return 30;
    return 0;
}
