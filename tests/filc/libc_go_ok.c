#include <errno.h>
#include <stdarg.h>

/* getopt permutes by default. err prints the program name and exits. */

int getopt(int, char **, const char *);
int getopt_long(int, char **, const char *, const void *, int *);
extern char *optarg;
extern int optind, opterr, optopt;

void warn(const char *, ...);
void warnx(const char *, ...);
void err(int, const char *, ...);
void errx(int, const char *, ...);
void vwarn(const char *, va_list);
void vwarnx(const char *, va_list);
void verr(int, const char *, va_list);
void verrx(int, const char *, va_list);

int setenv(const char *, const char *, int);
int unsetenv(const char *);
int fork(void);
int waitpid(int, int *, int);
void _Exit(int);
int dup(int);
int dup2(int, int);
int pipe(int *);
int close(int);
long read(int, void *, unsigned long);
long write(int, const void *, unsigned long);

struct option {
    const char *name;
    int has_arg;
    int *flag;
    int val;
};

typedef char filc_go_option_ok[(sizeof(struct option) == 32) ? 1 : -1];

static int eq(const char *a, const char *b)
{
    int i = 0;

    if (!a || !b)
        return 0;
    while (a[i] && a[i] == b[i])
        i++;
    return a[i] == b[i];
}

static int slen(const char *s)
{
    int n = 0;

    while (s[n])
        n++;
    return n;
}

static void reset_opt(void)
{
    optind = 1;
    optarg = 0;
    optopt = 0;
}

static void fill_long(struct option *lo, int *flag)
{
    lo[0].name = "file";
    lo[0].has_arg = 1;
    lo[0].flag = 0;
    lo[0].val = 'f';
    lo[1].name = "foo";
    lo[1].has_arg = 0;
    lo[1].flag = 0;
    lo[1].val = 'o';
    lo[2].name = "verbose";
    lo[2].has_arg = 0;
    lo[2].flag = flag;
    lo[2].val = 7;
    lo[3].name = 0;
    lo[3].has_arg = 0;
    lo[3].flag = 0;
    lo[3].val = 0;
}

static void do_vwarn(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vwarn(fmt, ap);
    va_end(ap);
}

static void do_vwarnx(const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    vwarnx(fmt, ap);
    va_end(ap);
}

static void do_verr(int status, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    verr(status, fmt, ap);
    va_end(ap);
}

static void do_verrx(int status, const char *fmt, ...)
{
    va_list ap;

    va_start(ap, fmt);
    verrx(status, fmt, ap);
    va_end(ap);
}

static int reap(int pid, int code)
{
    int st = 0;

    if (waitpid(pid, &st, 0) < 0)
        return 0;
    if ((st & 0x7f) != 0)
        return 0;
    return ((st >> 8) & 0xff) == code;
}

int main(void)
{
    int (*go)(int, char **, const char *);
    int (*gl)(int, char **, const char *, const void *, int *);
    void (*wfn)(const char *, ...);
    void (*efn)(int, const char *, ...);
    struct option lo[4];
    char *av[6];
    int flag = 0;
    int idx = -1;
    int c;
    int saved;
    int fds[2];
    int pid;
    int got = 0;
    int n;
    int i;
    char buf[512];
    char extra;
    const char *expect =
        "libc_go_ok: invalid option -- q\n"
        "libc_go_ok: v 5: Operation not permitted\n"
        "libc_go_ok: vx\n"
        "libc_go_ok: miss f: No such file or directory\n"
        "libc_go_ok: hi\n"
        "libc_go_ok: \n"
        "libc_go_ok: No such file or directory\n"
        "libc_go_ok: bad 4\n"
        "libc_go_ok: no: No such file or directory\n"
        "libc_go_ok: e z: Operation not permitted\n"
        "libc_go_ok: x\n";

    go = getopt;
    gl = getopt_long;
    wfn = warn;
    efn = errx;

    if (optind != 1 || opterr != 1)
        return 1;
    if (unsetenv("POSIXLY_CORRECT") != 0)
        return 2;

    saved = dup(2);
    if (saved < 0)
        return 3;
    fds[0] = -1;
    fds[1] = -1;
    if (pipe(fds) != 0)
        return 4;
    if (dup2(fds[1], 2) != 2)
        return 5;

    reset_opt();
    av[0] = "libc_go_ok";
    av[1] = "-a";
    av[2] = "foo";
    av[3] = "-b";
    av[4] = "bar";
    av[5] = 0;
    c = go(5, av, "ab");
    if (c != 'a' || optarg != 0)
        return 10;
    c = go(5, av, "ab");
    if (c != 'b' || optarg != 0)
        return 11;
    c = go(5, av, "ab");
    if (c != -1 || optind != 3)
        return 12;
    if (!eq(av[1], "-a") || !eq(av[2], "-b") || !eq(av[3], "foo")
            || !eq(av[4], "bar"))
        return 13;

    reset_opt();
    av[0] = "libc_go_ok";
    av[1] = "foo";
    av[2] = "-a";
    av[3] = 0;
    c = go(3, av, "a");
    if (c != 'a' || optarg != 0)
        return 20;
    c = go(3, av, "a");
    if (c != -1 || optind != 2)
        return 21;
    if (!eq(av[1], "-a") || !eq(av[2], "foo"))
        return 22;

    reset_opt();
    av[0] = "libc_go_ok";
    av[1] = "foo";
    av[2] = "-a";
    av[3] = 0;
    c = go(3, av, "+a");
    if (c != -1 || optind != 1 || !eq(av[1], "foo") || !eq(av[2], "-a"))
        return 30;

    reset_opt();
    av[0] = "libc_go_ok";
    av[1] = "-xy";
    av[2] = "-zVAL";
    av[3] = 0;
    c = go(3, av, "xyz:");
    if (c != 'x' || optarg != 0)
        return 40;
    c = go(3, av, "xyz:");
    if (c != 'y' || optarg != 0)
        return 41;
    c = go(3, av, "xyz:");
    if (c != 'z' || !eq(optarg, "VAL"))
        return 42;
    if (go(3, av, "xyz:") != -1)
        return 43;

    reset_opt();
    av[0] = "libc_go_ok";
    av[1] = "-b";
    av[2] = "VAL";
    av[3] = 0;
    c = go(3, av, "b:");
    if (c != 'b' || !eq(optarg, "VAL"))
        return 50;
    if (go(3, av, "b:") != -1 || optind != 3)
        return 51;

    reset_opt();
    av[0] = "libc_go_ok";
    av[1] = "-bVAL";
    av[2] = 0;
    c = go(2, av, "b:");
    if (c != 'b' || !eq(optarg, "VAL"))
        return 52;

    reset_opt();
    av[0] = "libc_go_ok";
    av[1] = "-ab";
    av[2] = "VAL";
    av[3] = 0;
    c = go(3, av, "ab:");
    if (c != 'a' || optarg != 0 || optind != 1)
        return 60;
    c = go(3, av, "ab:");
    if (c != 'b' || !eq(optarg, "VAL"))
        return 61;
    if (go(3, av, "ab:") != -1 || optind != 3)
        return 62;

    reset_opt();
    av[0] = "libc_go_ok";
    av[1] = "-";
    av[2] = "-a";
    av[3] = 0;
    c = go(3, av, "a");
    if (c != 'a' || optarg != 0)
        return 70;
    if (go(3, av, "a") != -1 || optind != 2)
        return 71;
    if (!eq(av[1], "-a") || !eq(av[2], "-"))
        return 72;

    reset_opt();
    av[0] = "libc_go_ok";
    av[1] = "foo";
    av[2] = "--";
    av[3] = "-a";
    av[4] = 0;
    c = go(4, av, "a");
    if (c != -1 || optind != 2)
        return 80;
    if (!eq(av[1], "--") || !eq(av[2], "foo") || !eq(av[3], "-a"))
        return 81;

    reset_opt();
    av[0] = "libc_go_ok";
    av[1] = "foo";
    av[2] = 0;
    c = go(2, av, "-a");
    if (c != 1 || !eq(optarg, "foo") || optind != 2)
        return 90;
    if (go(2, av, "-a") != -1)
        return 91;

    fill_long(lo, &flag);
    reset_opt();
    flag = 0;
    idx = -1;
    av[0] = "libc_go_ok";
    av[1] = "--verbose";
    av[2] = 0;
    c = gl(2, av, "", lo, &idx);
    if (c != 0 || flag != 7 || idx != 2 || optarg != 0)
        return 100;

    reset_opt();
    idx = -1;
    av[1] = "--file";
    av[2] = "zz";
    av[3] = 0;
    c = gl(3, av, "", lo, &idx);
    if (c != 'f' || idx != 0 || !eq(optarg, "zz"))
        return 101;

    reset_opt();
    idx = -1;
    av[1] = "--foo";
    av[2] = 0;
    c = gl(2, av, "", lo, &idx);
    if (c != 'o' || idx != 1 || optarg != 0)
        return 102;

    reset_opt();
    idx = -1;
    av[1] = "--file=y";
    av[2] = 0;
    c = gl(2, av, "", lo, &idx);
    if (c != 'f' || idx != 0 || !eq(optarg, "y"))
        return 103;

    reset_opt();
    idx = -1;
    av[1] = "--fi";
    av[2] = "zz";
    av[3] = 0;
    c = gl(3, av, "", lo, &idx);
    if (c != 'f' || idx != 0 || !eq(optarg, "zz"))
        return 104;

    reset_opt();
    opterr = 0;
    av[1] = "--f";
    av[2] = 0;
    c = gl(2, av, "", lo, 0);
    if (c != '?' || optopt != 0)
        return 105;

    reset_opt();
    av[1] = "--zzz";
    av[2] = 0;
    c = gl(2, av, "", lo, 0);
    if (c != '?' || optopt != 0)
        return 106;

    reset_opt();
    av[1] = "--file";
    av[2] = 0;
    c = gl(2, av, ":", lo, 0);
    if (c != ':' || optopt != 'f')
        return 107;

    reset_opt();
    av[1] = "-q";
    av[2] = 0;
    c = go(2, av, "a");
    if (c != '?' || optopt != 'q')
        return 108;

    reset_opt();
    av[1] = "-b";
    av[2] = 0;
    c = go(2, av, "b:");
    if (c != '?' || optopt != 'b')
        return 109;

    reset_opt();
    av[1] = "-b";
    av[2] = 0;
    c = go(2, av, ":b:");
    if (c != ':' || optopt != 'b')
        return 110;

    reset_opt();
    av[1] = "--file";
    av[2] = 0;
    c = go(2, av, "a");
    if (c != '?' || optopt != 0)
        return 111;

    reset_opt();
    if (setenv("POSIXLY_CORRECT", "1", 1) != 0)
        return 112;
    av[0] = "libc_go_ok";
    av[1] = "foo";
    av[2] = "-a";
    av[3] = 0;
    c = go(3, av, "a");
    if (c != -1 || optind != 1 || !eq(av[1], "foo") || !eq(av[2], "-a"))
        return 113;
    if (unsetenv("POSIXLY_CORRECT") != 0)
        return 114;

    reset_opt();
    opterr = 1;
    av[0] = "libc_go_ok";
    av[1] = "-q";
    av[2] = 0;
    c = go(2, av, "a");
    if (c != '?' || optopt != 'q')
        return 120;

    errno = 1;
    do_vwarn("v %d", 5);
    do_vwarnx("vx");
    errno = 2;
    wfn("miss %s", "f");
    warnx("hi");
    warnx(0);
    errno = 2;
    warn(0);

    pid = fork();
    if (pid < 0)
        return 130;
    if (pid == 0) {
        efn(9, "bad %d", 4);
        _Exit(97);
    }
    if (!reap(pid, 9))
        return 131;

    pid = fork();
    if (pid < 0)
        return 132;
    if (pid == 0) {
        errno = 2;
        err(3, "no");
        _Exit(97);
    }
    if (!reap(pid, 3))
        return 133;

    pid = fork();
    if (pid < 0)
        return 134;
    if (pid == 0) {
        errno = 1;
        do_verr(4, "e %s", "z");
        _Exit(97);
    }
    if (!reap(pid, 4))
        return 135;

    pid = fork();
    if (pid < 0)
        return 136;
    if (pid == 0) {
        do_verrx(5, "x");
        _Exit(97);
    }
    if (!reap(pid, 5))
        return 137;

    if (close(fds[1]) < 0)
        return 140;
    if (dup2(saved, 2) != 2)
        return 141;
    if (close(saved) < 0)
        return 142;
    while (got < (int)sizeof buf) {
        long r = read(fds[0], buf + got, sizeof buf - (unsigned)got);

        if (r < 0)
            return 143;
        if (r == 0)
            break;
        got += (int)r;
    }
    n = slen(expect);
    if (got != n) {
        if (got > 0)
            write(1, buf, (unsigned)got);
        return 144;
    }
    for (i = 0; i < n; i++) {
        if (buf[i] != expect[i]) {
            write(1, buf, (unsigned)got);
            return 145;
        }
    }
    if (read(fds[0], &extra, 1) != 0)
        return 146;
    if (close(fds[0]) < 0)
        return 147;
    if (write(1, "ok\n", 3) != 3)
        return 148;
    return 0;
}
