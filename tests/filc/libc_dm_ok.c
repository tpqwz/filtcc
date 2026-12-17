#include <errno.h>

/* daemon's parent exits. The child is a new session. */

int daemon(int, int);
int fork(void);
int pipe(int *);
int wait(int *);
int close(int);
int getpid(void);
int getsid(int);
char *getcwd(char *, unsigned long);
long read(int, void *, unsigned long);
long write(int, const void *, unsigned long);
void _Exit(int);

static void report(int fd, int extra)
{
    int rec[3];

    rec[0] = getpid();
    rec[1] = getsid(0);
    rec[2] = extra;
    write(fd, rec, 12);
    _Exit(0);
}

static void become(int nochdir, int noclose, int fd)
{
    char path[8];
    char b;
    char *g;
    int extra;

    errno = 7;
    if (daemon(nochdir, noclose) != 0)
        report(fd, 0);
    if (nochdir && noclose)
        extra = errno;
    else if (!nochdir) {
        g = getcwd(path, 8);
        extra = g && path[0] == '/' && path[1] == 0 && errno == 7;
    } else
        extra = read(0, &b, 1) == 0 && write(1, "x", 1) == 1 && errno == 7;
    report(fd, extra);
}

static int read_full(int fd, unsigned char *p, int n)
{
    int got = 0;

    while (got < n) {
        long r = read(fd, p + got, (unsigned long)(n - got));

        if (r <= 0)
            return -1;
        got += (int)r;
    }
    return 0;
}

static int once(int nochdir, int noclose, int expect)
{
    int fds[2];
    int child;
    int st;
    int rec[3];
    unsigned char *raw;

    if (pipe(fds) != 0)
        return 0;
    child = fork();
    if (child < 0)
        return 0;
    if (child == 0) {
        close(fds[0]);
        become(nochdir, noclose, fds[1]);
    }
    close(fds[1]);
    st = 0;
    if (wait(&st) != child)
        return 0;
    if ((st & 0x7f) != 0 || ((st >> 8) & 0xff) != 0)
        return 0;
    raw = (unsigned char *)rec;
    if (read_full(fds[0], raw, 12) != 0)
        return 0;
    close(fds[0]);
    if (rec[0] == child || rec[0] <= 0 || rec[1] != rec[0] || rec[2] != expect)
        return 0;
    return 1;
}

int main(void)
{
    if (!once(1, 1, 7))
        return 1;
    if (!once(0, 1, 1))
        return 2;
    if (!once(1, 0, 1))
        return 3;
    if (write(1, "ok\n", 3) != 3)
        return 4;
    return 0;
}
