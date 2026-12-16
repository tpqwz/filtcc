#include <errno.h>

int getuid(void);
int geteuid(void);
int getgid(void);
int getegid(void);
int setpgid(int, int);
int getpgrp(void);
int setsid(void);
int getpgid(int);
int getsid(int);
int getpid(void);
int fork(void);
int wait(int *);
void _Exit(int);
int fsync(int);
int fdatasync(int);
void sync(void);
int fchown(int, unsigned, unsigned);
int fchdir(int);
unsigned alarm(unsigned);
int nice(int);
int getpagesize(void);
int isatty(int);
char *ttyname(int);
int creat(const char *, unsigned);
int dirfd(void *);
int timespec_get(void *, int);
void *memrchr(const void *, int, unsigned long);
void swab(const void *, void *, long);
char *basename(char *);
char *dirname(char *);
int open(const char *, int, unsigned);
int close(int);
int unlink(const char *);
int pipe2(int *, int);
long write(int, const void *, unsigned long);
char *getcwd(char *, unsigned long);
void *opendir(const char *);
int closedir(void *);

static void scopy(char *d, const char *s)
{
    int i = 0;

    while (s[i]) {
        d[i] = s[i];
        i++;
    }
    d[i] = 0;
}

static int seq(const char *a, const char *b)
{
    int i = 0;

    if (!a || !b)
        return 0;
    while (a[i] && a[i] == b[i])
        i++;
    return a[i] == 0 && b[i] == 0;
}

static void path_of(char *d, int pid)
{
    static const char pre[] = "/tmp/filtcc-id-";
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

/* Credentials, sync, tty, and the POSIX path cutters. */
int main(void)
{
    int uid, gid, pid, child, st, fd, pfd, dfd, ps, n1, n2;
    unsigned prev, left;
    int fds[2];
    int (*gu)(void);
    int (*gp)(void);
    void *(*mr)(const void *, int, unsigned long);
    char *(*bn)(char *);
    char path[40];
    char old[256];
    char now[256];
    char m[8];
    char src[5];
    char dst[5];
    char b[16];
    long ts[2];
    void *dir;
    char *name;
    void *hit;

    gu = getuid;
    uid = gu();
    if (uid < 0 || uid != getuid() || uid != geteuid())
        return 1;
    gid = getgid();
    if (gid < 0 || gid != getegid())
        return 2;
    pid = getpid();
    if (pid <= 0)
        return 3;
    errno = 7;
    if (setpgid(0, 0) != 0 || errno != 7)
        return 4;
    if (getpgrp() <= 0 || getpgrp() != getpgid(0) || getpgid(0) != getpgid(pid))
        return 5;
    if (getsid(0) <= 0 || getsid(0) != getsid(pid))
        return 6;
    errno = 7;
    if (getpgid(-1) != -1 || errno != 3)
        return 7;

    child = fork();
    if (child < 0)
        return 8;
    if (child == 0) {
        int s = setsid();

        _Exit(s > 0 ? 0 : 1);
    }
    st = 0;
    if (wait(&st) != child)
        return 9;
    if ((st & 0x7f) != 0 || ((st >> 8) & 0xff) != 0)
        return 10;

    errno = 7;
    prev = alarm(30);
    left = alarm(0);
    if (prev != 0 || left == 0 || left > 30 || errno != 7)
        return 11;

    errno = 7;
    n1 = nice(0);
    if (n1 < -20 || n1 > 19)
        return 12;
    if (n1 == -1) {
        if (errno != 0)
            return 13;
    } else if (errno != 7)
        return 14;
    n2 = nice(0);
    if (n2 != n1)
        return 15;

    gp = getpagesize;
    ps = gp();
    if (ps < 4096 || (ps & (ps - 1)) || getpagesize() != ps)
        return 16;
    sync();

    path_of(path, pid);
    fd = creat(path, 0600);
    if (fd < 0)
        return 17;
    if (write(fd, "Z", 1) != 1) {
        close(fd);
        unlink(path);
        return 18;
    }
    errno = 7;
    if (fsync(fd) != 0 || fdatasync(fd) != 0 || errno != 7) {
        close(fd);
        unlink(path);
        return 19;
    }
    if (fchown(fd, (unsigned)uid, (unsigned)gid) != 0) {
        close(fd);
        unlink(path);
        return 20;
    }
    errno = 7;
    if (isatty(fd) != 0 || errno != 25) {
        close(fd);
        unlink(path);
        return 21;
    }
    close(fd);
    unlink(path);
    errno = 7;
    if (fsync(-1) != -1 || errno != 9)
        return 22;
    errno = 7;
    if (fdatasync(-1) != -1 || errno != 9)
        return 23;
    errno = 7;
    if (fchown(-1, (unsigned)uid, (unsigned)gid) != -1 || errno != 9)
        return 24;

    if (pipe2(fds, 0) != 0)
        return 25;
    errno = 7;
    if (isatty(fds[0]) != 0 || errno != 25) {
        close(fds[0]);
        close(fds[1]);
        return 26;
    }
    errno = 7;
    if (ttyname(fds[0]) != 0 || errno != 25) {
        close(fds[0]);
        close(fds[1]);
        return 27;
    }
    close(fds[0]);
    close(fds[1]);
    errno = 7;
    if (isatty(-1) != 0 || errno != 9)
        return 28;
    errno = 7;
    if (ttyname(-1) != 0 || errno != 9)
        return 29;
    if (isatty(1)) {
        name = ttyname(1);
        if (!name || name[0] != '/')
            return 30;
    }

    if (!getcwd(old, sizeof old) || old[0] != '/')
        return 31;
    dfd = open("/tmp", 0, 0);
    if (dfd < 0)
        return 32;
    if (fchdir(dfd) != 0) {
        close(dfd);
        return 33;
    }
    close(dfd);
    if (!getcwd(now, sizeof now) || !seq(now, "/tmp"))
        return 34;
    dfd = open(old, 0, 0);
    if (dfd < 0)
        return 35;
    if (fchdir(dfd) != 0) {
        close(dfd);
        return 36;
    }
    close(dfd);
    errno = 7;
    if (fchdir(-1) != -1 || errno != 9)
        return 37;

    dir = opendir("/tmp");
    if (!dir)
        return 38;
    if (dirfd(dir) < 0) {
        closedir(dir);
        return 39;
    }
    if (closedir(dir) != 0)
        return 40;

    ts[0] = 99;
    ts[1] = 99;
    errno = 7;
    if (timespec_get(ts, 0) != 0 || errno != 7 || ts[0] != 99 || ts[1] != 99)
        return 41;
    if (timespec_get(0, 2) != 0 || errno != 7)
        return 42;
    if (timespec_get(ts, 1) != 1 || ts[0] <= 0)
        return 43;

    m[0] = 'a';
    m[1] = 'b';
    m[2] = 'X';
    m[3] = 'c';
    m[4] = 'X';
    m[5] = 'd';
    m[6] = 0;
    m[7] = 0;
    mr = memrchr;
    hit = mr(m, 'X', 6);
    if (hit != m + 4)
        return 44;
    if (memrchr(m, 'Z', 6) != 0)
        return 45;
    if (memrchr(m, 'a', 0) != 0 || memrchr(0, 'a', 0) != 0)
        return 46;

    src[0] = 'a';
    src[1] = 'b';
    src[2] = 'c';
    src[3] = 'd';
    src[4] = 'e';
    dst[0] = 'Z';
    dst[1] = 'Z';
    dst[2] = 'Z';
    dst[3] = 'Z';
    dst[4] = 'Z';
    swab(src, dst, 1);
    swab(src, dst, 0);
    swab(src, dst, -3);
    if (dst[0] != 'Z')
        return 47;
    swab(src, dst, 4);
    if (dst[0] != 'b' || dst[1] != 'a' || dst[2] != 'd' || dst[3] != 'c'
        || dst[4] != 'Z')
        return 48;
    dst[0] = 'Z';
    dst[1] = 'Z';
    dst[2] = 'Z';
    swab(src, dst, 3);
    if (dst[0] != 'b' || dst[1] != 'a' || dst[2] != 'Z')
        return 49;

    bn = basename;
    scopy(b, "a//b");
    if (!seq(bn(b), "b"))
        return 50;
    scopy(b, "a//b");
    if (!seq(dirname(b), "a") || !seq(b, "a"))
        return 51;
    scopy(b, "usr");
    if (!seq(dirname(b), "."))
        return 52;
    if (!seq(basename(0), ".") || !seq(dirname(0), "."))
        return 53;
    scopy(b, "");
    if (!seq(basename(b), ".") || !seq(dirname(b), "."))
        return 54;
    scopy(b, "/");
    if (!seq(basename(b), "/"))
        return 55;
    scopy(b, "/");
    if (!seq(dirname(b), "/"))
        return 56;
    scopy(b, "//usr");
    if (!seq(dirname(b), "/"))
        return 57;
    scopy(b, "foo/bar/");
    if (!seq(basename(b), "bar"))
        return 58;
    scopy(b, "///");
    if (!seq(basename(b), "/") || !seq(b, "/"))
        return 59;
    scopy(b, "///");
    if (!seq(dirname(b), "/"))
        return 60;

    if (write(1, "ok\n", 3) != 3)
        return 61;
    return 0;
}
