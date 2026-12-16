#include <errno.h>
#include <fcntl.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

static int ends(const char *s, const char *suf)
{
    const char *p = s;
    const char *q = suf;

    while (*p)
        p++;
    while (*q)
        q++;
    while (q != suf) {
        if (p == s || *--p != *--q)
            return 0;
    }
    return 1;
}

static int same(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

/* Directory, link, and cwd calls on paths this process creates. */
int main(void)
{
    struct stat st;
    char cw[256], link[256];
    char *heap;
    int fd, file;
    long n;
    unsigned long ino;
    int (*ls)(const char *, struct stat *);
    int (*fa)(int, const char *, struct stat *, int);
    int (*mk)(const char *, mode_t);
    int (*ul)(const char *);
    int (*rm)(const char *);
    char *(*gw)(char *, unsigned long);
    long (*rl)(int, const char *, char *, unsigned long);
    int (*ac)(int, const char *, int, int);

    unlink("/tmp/filtcc-fs2-dir/a");
    rmdir("/tmp/filtcc-fs2-dir");
    if (chdir("/tmp") != 0)
        return 2;

    st.st_mode = 0;
    ls = lstat;
    if (ls("/proc/self/cwd", &st) != 0 || !S_ISLNK(st.st_mode))
        return 3;
    st.st_mode = 0;
    if (stat("/proc/self/cwd", &st) != 0 || !S_ISDIR(st.st_mode))
        return 4;
    ino = st.st_ino;
    st.st_mode = 0;
    fa = fstatat;
    if (fa(AT_FDCWD, "/proc/self/cwd", &st, AT_SYMLINK_NOFOLLOW) != 0
        || !S_ISLNK(st.st_mode))
        return 5;
    st.st_mode = 0;
    if (fstatat(AT_FDCWD, "/proc/self/cwd", &st, 0) != 0 || !S_ISDIR(st.st_mode)
        || st.st_ino != ino)
        return 6;

    gw = getcwd;
    if (gw(cw, sizeof cw) != cw || !ends(cw, "tmp"))
        return 7;
    heap = getcwd(0, 0);
    if (!heap || !same(heap, cw))
        return 8;
    free(heap);
    errno = 7;
    if (getcwd(cw, 1) != 0 || errno != 34)
        return 9;

    rl = readlinkat;
    n = rl(AT_FDCWD, "/proc/self/cwd", link, sizeof link);
    if (n < 4 || n >= (long)sizeof link || link[n - 3] != 't' || link[n - 2] != 'm'
        || link[n - 1] != 'p')
        return 10;
    fd = openat(AT_FDCWD, "/proc/self", O_RDONLY | O_DIRECTORY, 0);
    if (fd < 3)
        return 11;
    n = readlinkat(fd, "cwd", link, sizeof link);
    if (close(fd) != 0)
        return 12;
    if (n < 4 || link[n - 3] != 't' || link[n - 2] != 'm' || link[n - 1] != 'p')
        return 13;

    mk = mkdir;
    if (mk("filtcc-fs2-dir", 0700) != 0)
        return 14;
    errno = 7;
    if (mkdir("filtcc-fs2-dir", 0700) != -1 || errno != 17)
        return 15;
    ac = faccessat;
    if (ac(AT_FDCWD, "filtcc-fs2-dir", W_OK, 0) != 0)
        return 16;
    if (faccessat(AT_FDCWD, "filtcc-fs2-dir", W_OK, AT_EACCESS) != 0)
        return 17;
    errno = 7;
    if (faccessat(AT_FDCWD, "filtcc-fs2-dir", F_OK, 0x400000) != -1 || errno != 22)
        return 18;

    fd = openat(AT_FDCWD, "filtcc-fs2-dir", O_RDONLY | O_DIRECTORY, 0);
    if (fd < 3)
        return 19;
    file = openat(fd, "a", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file < 3)
        return 20;
    if (write(file, "xy", 2) != 2 || close(file) != 0)
        return 21;
    st.st_mode = 0;
    if (fstatat(fd, "a", &st, 0) != 0 || st.st_size != 2 || !S_ISREG(st.st_mode))
        return 22;
    if (close(fd) != 0)
        return 23;
    errno = 7;
    rm = rmdir;
    if (rm("filtcc-fs2-dir") != -1 || errno != 39)
        return 24;
    ul = unlink;
    if (ul("filtcc-fs2-dir/a") != 0)
        return 25;
    if (rmdir("filtcc-fs2-dir") != 0)
        return 26;
    errno = 7;
    if (rmdir("filtcc-fs2-dir") != -1 || errno != 2)
        return 27;
    errno = 7;
    if (unlink("filtcc-fs2-missing") != -1 || errno != 2)
        return 28;
    errno = 7;
    if (faccessat(AT_FDCWD, "filtcc-fs2-missing", R_OK, 0) != -1 || errno != 2)
        return 29;
    if (write(1, "ok\n", 3) != 3)
        return 30;
    return 0;
}
