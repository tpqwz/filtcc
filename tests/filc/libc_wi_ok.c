#include <errno.h>

/* waitid reports the child in a 128-byte record. */

int waitid(int, int, void *, int);
int fork(void);
int pipe(int *);
int close(int);
int kill(int, int);
int waitpid(int, int *, int);
int getuid(void);
long read(int, void *, unsigned long);
void _Exit(int);
long write(int, const void *, unsigned long);

int main(void)
{
    int info[32];
    int fds[2];
    int pid;
    int st;
    char b;

    errno = 7;
    if (waitid(1, 1, 0, 4) != -1 || errno != 10)
        return 1;
    errno = 7;
    if (waitid(99, 0, info, 4) != -1 || errno != 22)
        return 2;
    errno = 7;
    if (waitid(1, 1, info, 0) != -1 || errno != 22)
        return 13;

    pid = fork();
    if (pid < 0)
        return 3;
    if (pid == 0)
        _Exit(42);
    errno = 7;
    if (waitid(1, pid, info, 4) != 0 || errno != 7)
        return 4;
    if (info[0] != 17 || info[2] != 1 || info[4] != pid || info[6] != 42)
        return 5;
    if (info[5] != getuid())
        return 6;

    if (pipe(fds) != 0)
        return 7;
    pid = fork();
    if (pid < 0)
        return 8;
    if (pid == 0) {
        close(fds[1]);
        read(fds[0], &b, 1);
        _Exit(0);
    }
    close(fds[0]);
    errno = 7;
    if (waitid(1, pid, info, 5) != 0 || errno != 7 || info[4] != 0) {
        kill(pid, 9);
        waitpid(pid, &st, 0);
        return 9;
    }
    if (kill(pid, 9) != 0) {
        waitpid(pid, &st, 0);
        return 10;
    }
    st = 0;
    if (waitpid(pid, &st, 0) != pid)
        return 11;

    if (write(1, "ok\n", 3) != 3)
        return 12;
    return 0;
}
