#include <errno.h>

int rand_r(unsigned *);
void srand48(long);
unsigned short *seed48(unsigned short *);
long lrand48(void);
long mrand48(void);
long nrand48(unsigned short *);
long jrand48(unsigned short *);
double drand48(void);
double erand48(unsigned short *);
int at_quick_exit(void (*)(void));
void quick_exit(int);
int atexit(void (*)(void));
int on_exit(void (*)(int, void *), void *);
void exit(int);
int clearenv(void);
int setenv(const char *, const char *, int);
int unsetenv(const char *);
char *getenv(const char *);
int strverscmp(const char *, const char *);
void *reallocarray(void *, unsigned long, unsigned long);
void free(void *);
int gettid(void);
int getpid(void);
int sched_yield(void);
int getpriority(int, unsigned);
int setpriority(int, unsigned, int);
int nice(int);
int timespec_getres(void *, int);
int posix_fadvise(int, long, long, int);
int posix_fallocate(int, long, long);
long copy_file_range(int, long *, int, long *, unsigned long, unsigned);
void closefrom(int);
int lockf(int, int, long);
char *tempnam(const char *, const char *);
int creat(const char *, unsigned);
int open(const char *, int, unsigned);
int close(int);
int unlink(const char *);
int dup2(int, int);
int pipe2(int *, int);
int fork(void);
int wait(int *);
void _Exit(int);
long read(int, void *, unsigned long);
long write(int, const void *, unsigned long);
long lseek(int, long, int);

static int rx_fd;

static void rx_at(void)
{
    char c = 'A';

    (void)write(rx_fd, &c, 1);
}

static void rx_qe(void)
{
    char c = 'Q';

    (void)write(rx_fd, &c, 1);
}

static void rx_on(int code, void *arg)
{
    char c = (char)code;

    if (arg == (void *)5)
        c = (char)(code + 1);
    (void)write(rx_fd, &c, 1);
}

static void path_of(char *d, const char *pre, int pid)
{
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

static int prefix(const char *a, const char *b)
{
    int i = 0;

    while (b[i]) {
        if (a[i] != b[i])
            return 0;
        i++;
    }
    return 1;
}

/* Random streams, exit hooks, and file helpers. */
int main(void)
{
    unsigned seed = 1;
    unsigned seed2 = 1;
    unsigned short neu[3];
    unsigned short xs[3];
    unsigned short *old;
    int (*rr)(unsigned *);
    int (*sv)(const char *, const char *);
    void *(*ra)(void *, unsigned long, unsigned long);
    int a, b, pid, fd, out, child, st, high;
    int fds[2];
    long sz;
    long ts[2];
    union { double d; unsigned long long u; } d1, d2;
    char *p;
    char *name;
    char path[48];
    char path2[48];
    char buf[8];
    char byte;
    int pr;

    rr = rand_r;
    a = rr(&seed);
    b = rand_r(&seed2);
    if (a != b || a < 0 || a > 32767 || seed == 1 || seed != seed2)
        return 1;
    if (rand_r(&seed) < 0)
        return 2;

    srand48(1);
    if (lrand48() != 89400484L)
        return 3;
    srand48(1);
    if (mrand48() != 178800969L)
        return 4;
    srand48(1);
    d1.d = drand48();
    xs[0] = 0x330e;
    xs[1] = 1;
    xs[2] = 0;
    d2.d = erand48(xs);
    if (d1.u != d2.u || d1.u != 0x3fa5509292a20200ull)
        return 5;
    xs[0] = 0x330e;
    xs[1] = 1;
    xs[2] = 0;
    if (nrand48(xs) != 89400484L)
        return 6;
    xs[0] = 0x330e;
    xs[1] = 1;
    xs[2] = 0;
    if (jrand48(xs) != 178800969L)
        return 7;
    neu[0] = 1;
    neu[1] = 2;
    neu[2] = 3;
    srand48(1);
    old = seed48(neu);
    if (!old || old[0] != 0x330e || old[1] != 1 || old[2] != 0)
        return 8;
    if (lrand48() == 89400484L)
        return 9;

    sv = strverscmp;
    if (sv("a", "a") != 0 || strverscmp("a2", "a10") >= 0)
        return 10;
    if (strverscmp("a10", "a2") <= 0 || strverscmp("foo", "bar") <= 0)
        return 11;
    if (strverscmp("01", "1") >= 0 || strverscmp("9", "10") >= 0)
        return 12;
    if (strverscmp("a1", "a1b") >= 0 || strverscmp("", "a") >= 0)
        return 13;

    ra = reallocarray;
    p = ra(0, 4, 4);
    if (!p)
        return 14;
    p[0] = 1;
    p[15] = 2;
    free(p);
    errno = 7;
    if (reallocarray(0, 3, (unsigned long)-1 / 2) || errno != 12)
        return 15;

    pid = getpid();
    if (gettid() != pid || pid <= 0)
        return 16;
    errno = 7;
    if (sched_yield() != 0 || errno != 7)
        return 17;
    errno = 7;
    pr = getpriority(0, 0);
    if (pr < -20 || pr > 19)
        return 18;
    if (pr == -1) {
        if (errno != 0)
            return 19;
    } else if (errno != 7)
        return 20;
    if (nice(0) != pr)
        return 21;
    errno = 7;
    if (setpriority(0, 0, pr) != 0 || errno != 7)
        return 22;

    ts[0] = 99;
    ts[1] = 99;
    errno = 7;
    if (timespec_getres(ts, 0) != 0 || errno != 7 || ts[0] != 99)
        return 23;
    if (timespec_getres(ts, 1) != 1 || (ts[0] == 0 && ts[1] == 0))
        return 24;

    path_of(path, "/tmp/filtcc-rx-", pid);
    path_of(path2, "/tmp/filtcc-ry-", pid);
    fd = creat(path, 0600);
    if (fd < 0)
        return 25;
    if (write(fd, "hello", 5) != 5) {
        close(fd);
        unlink(path);
        return 26;
    }
    errno = 7;
    if (posix_fadvise(fd, 0, 0, 0) != 0 || errno != 7) {
        close(fd);
        unlink(path);
        return 27;
    }
    errno = 7;
    if (posix_fadvise(-1, 0, 0, 0) != 9 || errno != 7) {
        close(fd);
        unlink(path);
        return 28;
    }
    errno = 7;
    if (posix_fallocate(fd, 0, 16) != 0) {
        close(fd);
        unlink(path);
        return 29;
    }
    sz = lseek(fd, 0, 2);
    if (sz < 16) {
        close(fd);
        unlink(path);
        return 30;
    }
    errno = 7;
    if (posix_fallocate(-1, 0, 1) != 9 || errno != 7) {
        close(fd);
        unlink(path);
        return 31;
    }
    if (lockf(fd, 1, 0) != 0 || lockf(fd, 3, 0) != 0 || lockf(fd, 0, 0) != 0) {
        close(fd);
        unlink(path);
        return 32;
    }
    errno = 7;
    if (lockf(-1, 3, 0) != -1 || errno != 9) {
        close(fd);
        unlink(path);
        return 33;
    }
    errno = 7;
    if (lockf(fd, 9, 0) != -1 || errno != 22) {
        close(fd);
        unlink(path);
        return 34;
    }
    if (lseek(fd, 0, 0) != 0) {
        close(fd);
        unlink(path);
        return 35;
    }
    out = creat(path2, 0600);
    if (out < 0) {
        close(fd);
        unlink(path);
        return 36;
    }
    errno = 7;
    if (copy_file_range(fd, 0, out, 0, 1, 1) != -1 || errno != 22) {
        close(fd);
        close(out);
        unlink(path);
        unlink(path2);
        return 37;
    }
    /* creat is write-only, so the source cannot be read yet. */
    errno = 7;
    if (copy_file_range(fd, 0, out, 0, 5, 0) != -1 || errno != 9) {
        close(fd);
        close(out);
        unlink(path);
        unlink(path2);
        return 38;
    }
    close(fd);
    fd = open(path, 0, 0);
    if (fd < 0) {
        close(out);
        unlink(path);
        unlink(path2);
        return 38;
    }
    if (copy_file_range(fd, 0, out, 0, 5, 0) != 5) {
        close(fd);
        close(out);
        unlink(path);
        unlink(path2);
        return 38;
    }
    close(out);
    out = open(path2, 0, 0);
    if (out < 0) {
        close(fd);
        unlink(path);
        unlink(path2);
        return 39;
    }
    if (lseek(out, 0, 0) != 0 || read(out, buf, 5) != 5) {
        close(fd);
        close(out);
        unlink(path);
        unlink(path2);
        return 39;
    }
    if (buf[0] != 'h' || buf[4] != 'o') {
        close(fd);
        close(out);
        unlink(path);
        unlink(path2);
        return 40;
    }
    high = dup2(fd, 90);
    if (high != 90) {
        close(fd);
        close(out);
        unlink(path);
        unlink(path2);
        return 41;
    }
    closefrom(90);
    errno = 7;
    if (close(90) >= 0 || errno != 9) {
        close(fd);
        close(out);
        unlink(path);
        unlink(path2);
        return 42;
    }
    close(fd);
    close(out);
    unlink(path);
    unlink(path2);

    if (unsetenv("TMPDIR") != 0 && errno != 0)
        return 43;
    name = tempnam("/tmp", "rx");
    if (!name || !prefix(name, "/tmp/rx"))
        return 44;
    errno = 7;
    if (open(name, 0, 0) >= 0 || errno != 2) {
        free(name);
        return 45;
    }
    free(name);

    if (at_quick_exit(0) != -1 || on_exit(0, 0) != -1)
        return 46;
    if (pipe2(fds, 0) != 0)
        return 47;
    child = fork();
    if (child < 0)
        return 48;
    if (child == 0) {
        rx_fd = fds[1];
        if (atexit(rx_at) != 0)
            _Exit(2);
        if (at_quick_exit(rx_qe) != 0)
            _Exit(3);
        quick_exit(9);
    }
    st = 0;
    if (wait(&st) != child)
        return 49;
    if ((st & 0x7f) != 0 || ((st >> 8) & 0xff) != 9)
        return 50;
    if (read(fds[0], &byte, 1) != 1 || byte != 'Q')
        return 51;
    close(fds[0]);
    close(fds[1]);

    if (pipe2(fds, 0) != 0)
        return 52;
    child = fork();
    if (child < 0)
        return 53;
    if (child == 0) {
        rx_fd = fds[1];
        if (atexit(rx_at) != 0)
            _Exit(2);
        if (on_exit(rx_on, (void *)5) != 0)
            _Exit(3);
        exit(6);
    }
    st = 0;
    if (wait(&st) != child)
        return 54;
    if ((st & 0x7f) != 0 || ((st >> 8) & 0xff) != 6)
        return 55;
    if (read(fds[0], buf, 2) != 2 || buf[0] != 7 || buf[1] != 'A')
        return 56;
    close(fds[0]);
    close(fds[1]);

    if (setenv("FILC_RX", "1", 1) != 0)
        return 57;
    if (!getenv("FILC_RX") || clearenv() != 0)
        return 58;
    if (getenv("FILC_RX") || getenv("PATH"))
        return 59;
    if (setenv("FILC_RX", "2", 1) != 0 || !getenv("FILC_RX"))
        return 60;

    if (write(1, "ok\n", 3) != 3)
        return 61;
    return 0;
}
