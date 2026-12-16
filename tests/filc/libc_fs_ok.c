#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

/* Path calls on a directory this process creates under /tmp. */
int main(void)
{
    struct stat st, st2;
    char link[256];
    int fd;
    long n;
    unsigned long ino;
    int (*ch)(const char *);
    int (*mk)(int, const char *, mode_t);
    int (*ac)(const char *, int);
    int (*cm)(const char *, mode_t);
    int (*stf)(const char *, struct stat *);
    int (*fst)(int, struct stat *);
    long (*rl)(const char *, char *, unsigned long);
    int (*ul)(int, const char *, int);

    unlinkat(AT_FDCWD, "filtcc-fs-dir/a", 0);
    unlinkat(AT_FDCWD, "/tmp/filtcc-fs-dir/a", 0);
    unlinkat(AT_FDCWD, "filtcc-fs-dir", AT_REMOVEDIR);
    unlinkat(AT_FDCWD, "/tmp/filtcc-fs-dir", AT_REMOVEDIR);

    ch = chdir;
    if (ch("/tmp") != 0)
        return 2;
    mk = mkdirat;
    if (mk(AT_FDCWD, "filtcc-fs-dir", 0755) != 0)
        return 3;
    cm = chmod;
    if (cm("filtcc-fs-dir", 0700) != 0)
        return 4;
    ac = access;
    if (ac("filtcc-fs-dir", F_OK) != 0 || ac("filtcc-fs-dir", W_OK) != 0)
        return 5;
    stf = stat;
    if (stf("filtcc-fs-dir", &st) != 0 || !S_ISDIR(st.st_mode)
        || (st.st_mode & 0777) != 0700)
        return 6;
    fd = openat(AT_FDCWD, "filtcc-fs-dir", O_RDONLY | O_DIRECTORY, 0);
    if (fd < 3)
        return 7;
    fst = fstat;
    if (fst(fd, &st2) != 0 || !S_ISDIR(st2.st_mode) || st2.st_ino != st.st_ino)
        return 8;
    if (close(fd) != 0)
        return 9;
    fd = openat(AT_FDCWD, "filtcc-fs-dir/a", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd < 3)
        return 10;
    if (write(fd, "xy", 2) != 2)
        return 11;
    if (fstat(fd, &st) != 0 || st.st_size != 2 || !S_ISREG(st.st_mode))
        return 12;
    ino = st.st_ino;
    if (close(fd) != 0)
        return 13;
    if (chmod("filtcc-fs-dir/a", 0600) != 0)
        return 14;
    if (stat("filtcc-fs-dir/a", &st) != 0 || st.st_size != 2 || st.st_ino != ino
        || (st.st_mode & 0777) != 0600)
        return 15;
    rl = readlink;
    n = rl("/proc/self/cwd", link, sizeof link);
    if (n < 4 || n >= (long)sizeof link || link[n - 3] != 't' || link[n - 2] != 'm'
        || link[n - 1] != 'p')
        return 16;
    errno = 7;
    if (readlink("/tmp", link, sizeof link) != -1 || errno != 22)
        return 17;
    ul = unlinkat;
    if (ul(AT_FDCWD, "filtcc-fs-dir/a", 0) != 0)
        return 18;
    errno = 7;
    if (access("filtcc-fs-dir/a", F_OK) != -1 || errno != 2)
        return 19;
    if (unlinkat(AT_FDCWD, "filtcc-fs-dir", AT_REMOVEDIR) != 0)
        return 20;
    errno = 7;
    if (access("filtcc-fs-dir", F_OK) != -1 || errno != 2)
        return 21;
    errno = 7;
    if (fstat(-1, &st) != -1 || errno != 9)
        return 22;
    errno = 7;
    if (chdir("/tmp/filtcc-fs-missing") != -1 || errno != 2)
        return 23;
    fd = open("/tmp/filtcc-fs-dir/a", O_RDONLY, 0);
    if (fd >= 0) {
        close(fd);
        return 24;
    }
    if (write(1, "ok\n", 3) != 3)
        return 25;
    return 0;
}
