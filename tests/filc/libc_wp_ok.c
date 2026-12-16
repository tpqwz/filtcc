#include <errno.h>
#include <sys/wait.h>
#include <unistd.h>

/* No child is ECHILD. An unknown option is EINVAL. The status stays put. */
int main(void)
{
    int status;
    int n;
    pid_t (*fn)(pid_t, int *, int);

    status = 0x5a5a5a5a;
    errno = 7;
    n = waitpid(-1, &status, WNOHANG);
    if (n != -1 || errno != 10 || status != 0x5a5a5a5a)
        return 2;
    errno = 7;
    n = waitpid(-1, 0, WNOHANG);
    if (n != -1 || errno != 10)
        return 3;
    fn = waitpid;
    status = 0x5a5a5a5a;
    errno = 7;
    n = fn(1, &status, 0);
    if (n != -1 || errno != 10 || status != 0x5a5a5a5a)
        return 4;
    errno = 7;
    n = fn(-1, 0, 0);
    if (n != -1 || errno != 10)
        return 5;
    status = 0x5a5a5a5a;
    errno = 7;
    n = waitpid(-1, &status, 16);
    if (n != -1 || errno != 22 || status != 0x5a5a5a5a)
        return 6;
    if (write(1, "ok\n", 3) != 3)
        return 7;
    return 0;
}
