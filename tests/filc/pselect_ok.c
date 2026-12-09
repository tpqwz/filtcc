#include <signal.h>
#include <sys/select.h>
#include <time.h>
int main(void)
{
    struct timespec ts;
    sigset_t set;
    int n;
    int (*fn)(int, fd_set *, fd_set *, fd_set *, const struct timespec *,
        const sigset_t *);
    ts.tv_sec = 0;
    ts.tv_nsec = 0;
    sigemptyset(&set);
    n = pselect(0, 0, 0, 0, &ts, &set);
    if (n != 0)
        return 2;
    n = pselect(0, 0, 0, 0, &ts, 0);
    if (n != 0)
        return 3;
    fn = pselect;
    n = fn(0, 0, 0, 0, &ts, &set);
    if (n != 0)
        return 4;
    return 0;
}
