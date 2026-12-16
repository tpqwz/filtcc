#include <errno.h>

int getpid(void);
int getppid(void);
int fork(void);
int vfork(void);
int wait(int *);
void _Exit(int);
int kill(int, int);
int dup(int);
int dup2(int, int);
int dup3(int, int, int);
int fcntl(int, int, long);
int pipe2(int *, int);
unsigned sleep(unsigned);
int usleep(unsigned);
int ftruncate(int, long);
int open(const char *, int, unsigned);
int close(int);
long read(int, void *, unsigned long);
long write(int, const void *, unsigned long);
long lseek(int, long, int);
int unlink(const char *);

static void path_of(char *d, int pid)
{
    static const char pre[] = "/tmp/filtcc-px-";
    char rev[16];
    int n = 0;
    int i = 0;

    while (pre[i]) {
        d[i] = pre[i];
        i++;
    }
    if (pid <= 0)
        rev[n++] = '0';
    while (pid > 0 && n < 16) {
        rev[n++] = (char)('0' + pid % 10);
        pid /= 10;
    }
    while (n > 0)
        d[i++] = rev[--n];
    d[i] = 0;
}

/* Process and descriptor calls. The vfork child only exits. */
int main(void)
{
    int pid;
    int ppid;
    int child;
    int st;
    int fds[2];
    int d;
    int fd;
    int (*gp)(void);
    char path[40];
    char byte;

    gp = getpid;
    pid = gp();
    ppid = getppid();
    if (pid <= 0 || ppid < 0 || pid == ppid)
        return 1;
    errno = 7;
    if (kill(pid, 0) != 0 || errno != 7)
        return 2;
    errno = 7;
    if (kill(2147483647, 0) != -1 || errno != 3)
        return 3;
    if (sleep(0) != 0)
        return 4;
    errno = 7;
    if (usleep(0) != 0 || errno != 7)
        return 5;
    errno = 7;
    if (usleep(1000) != 0 || errno != 7)
        return 6;
    errno = 7;
    if (usleep(1000000u) != -1 || errno != 22)
        return 7;

    child = fork();
    if (child < 0)
        return 8;
    if (child == 0)
        _Exit(42);
    st = 0;
    if (wait(&st) != child)
        return 9;
    if ((st & 0x7f) != 0 || ((st >> 8) & 0xff) != 42)
        return 10;

    child = vfork();
    if (child < 0)
        return 11;
    if (child == 0)
        _Exit(42);
    st = 0;
    if (wait(&st) != child)
        return 12;
    if ((st & 0x7f) != 0 || ((st >> 8) & 0xff) != 42)
        return 13;

    if (pipe2(fds, 0x80000) != 0)
        return 14;
    if ((fcntl(fds[0], 1, 0) & 1) == 0)
        return 15;
    d = dup(fds[0]);
    if (d < 0)
        return 16;
    if (dup2(fds[0], 40) != 40)
        return 17;
    if (dup3(fds[0], 41, 0x80000) != 41)
        return 18;
    if ((fcntl(41, 1, 0) & 1) == 0)
        return 19;
    if (write(fds[1], "Q", 1) != 1)
        return 20;
    byte = 0;
    if (read(d, &byte, 1) != 1 || byte != 'Q')
        return 21;

    path_of(path, pid);
    fd = open(path, 2 | 0x40 | 0x200, 0600);
    if (fd < 0)
        return 22;
    errno = 7;
    if (ftruncate(fd, 40) != 0 || errno != 7)
        return 23;
    if (lseek(fd, 0, 2) != 40)
        return 24;
    if (close(fd) != 0)
        return 25;
    if (unlink(path) != 0)
        return 26;
    if (write(1, "ok\n", 3) != 3)
        return 27;
    return 0;
}
