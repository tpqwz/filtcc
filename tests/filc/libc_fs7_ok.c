#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

static void cleanup(void)
{
    unlink("filtcc-fs7/a");
    unlink("filtcc-fs7/sym");
    rmdir("filtcc-fs7");
}

/* File timestamps through utimensat and futimens. A null path updates the fd. */
int main(void)
{
    struct stat st;
    struct timespec ts[2];
    int fd, file;
    int (*ut)(int, const char *, const struct timespec *, int);
    int (*fu)(int, const struct timespec *);
    char *nullpath;

    if (chdir("/tmp") != 0)
        return 2;
    cleanup();
    if (mkdir("filtcc-fs7", 0700) != 0)
        return 3;
    fd = openat(AT_FDCWD, "filtcc-fs7", O_RDONLY | O_DIRECTORY, 0);
    if (fd < 3)
        return 4;
    file = openat(fd, "a", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file < 3 || write(file, "xy", 2) != 2)
        return 5;

    ts[0].tv_sec = 1000;
    ts[0].tv_nsec = 111;
    ts[1].tv_sec = 2000;
    ts[1].tv_nsec = 222;
    ut = utimensat;
    if (ut(fd, "a", ts, 0) != 0)
        return 6;
    if (fstatat(fd, "a", &st, 0) != 0)
        return 7;
    if (st.st_atim.tv_sec != 1000 || st.st_atim.tv_nsec != 111)
        return 8;
    if (st.st_mtim.tv_sec != 2000 || st.st_mtim.tv_nsec != 222)
        return 9;

    ts[0].tv_sec = 0;
    ts[0].tv_nsec = UTIME_OMIT;
    ts[1].tv_sec = 3000;
    ts[1].tv_nsec = 333;
    if (utimensat(fd, "a", ts, 0) != 0)
        return 10;
    if (fstatat(fd, "a", &st, 0) != 0)
        return 11;
    if (st.st_atim.tv_sec != 1000 || st.st_atim.tv_nsec != 111)
        return 12;
    if (st.st_mtim.tv_sec != 3000 || st.st_mtim.tv_nsec != 333)
        return 13;

    if (symlinkat("a", fd, "sym") != 0)
        return 14;
    ts[0].tv_sec = 4000;
    ts[0].tv_nsec = 0;
    ts[1].tv_sec = 4001;
    ts[1].tv_nsec = 444;
    if (utimensat(fd, "sym", ts, AT_SYMLINK_NOFOLLOW) != 0)
        return 15;
    if (fstatat(fd, "sym", &st, AT_SYMLINK_NOFOLLOW) != 0)
        return 16;
    if (st.st_mtim.tv_sec != 4001 || st.st_mtim.tv_nsec != 444)
        return 17;
    if (fstatat(fd, "a", &st, 0) != 0)
        return 18;
    if (st.st_mtim.tv_sec != 3000 || st.st_mtim.tv_nsec != 333)
        return 19;

    ts[0].tv_sec = 5000;
    ts[0].tv_nsec = 5;
    ts[1].tv_sec = 6000;
    ts[1].tv_nsec = 6;
    fu = futimens;
    if (fu(file, ts) != 0)
        return 20;
    if (fstatat(fd, "a", &st, 0) != 0)
        return 21;
    if (st.st_atim.tv_sec != 5000 || st.st_atim.tv_nsec != 5)
        return 22;
    if (st.st_mtim.tv_sec != 6000 || st.st_mtim.tv_nsec != 6)
        return 23;

    ts[0].tv_sec = 7000;
    ts[0].tv_nsec = 7;
    ts[1].tv_sec = 8000;
    ts[1].tv_nsec = 8;
    nullpath = 0;
    if (utimensat(file, nullpath, ts, 0) != 0)
        return 24;
    if (fstatat(fd, "a", &st, 0) != 0)
        return 25;
    if (st.st_atim.tv_sec != 7000 || st.st_atim.tv_nsec != 7)
        return 26;
    if (st.st_mtim.tv_sec != 8000 || st.st_mtim.tv_nsec != 8)
        return 27;

    errno = 7;
    if (utimensat(fd, "missing", ts, 0) != -1 || errno != 2)
        return 28;
    ts[0].tv_sec = 1000;
    ts[0].tv_nsec = 1000000000;
    ts[1].tv_sec = 2000;
    ts[1].tv_nsec = 0;
    errno = 7;
    if (utimensat(fd, "a", ts, 0) != -1 || errno != 22)
        return 29;
    if (fstatat(fd, "a", &st, 0) != 0)
        return 30;
    if (st.st_mtim.tv_sec != 8000 || st.st_mtim.tv_nsec != 8)
        return 31;

    ts[0].tv_sec = 1000;
    ts[0].tv_nsec = 0;
    ts[1].tv_sec = 1000;
    ts[1].tv_nsec = 0;
    errno = 7;
    if (utimensat(fd, "a", ts, 0x400000) != -1 || errno != 22)
        return 32;
    if (fstatat(fd, "a", &st, 0) != 0 || st.st_mtim.tv_sec != 8000)
        return 33;

    if (utimensat(fd, "a", 0, 0) != 0)
        return 34;
    if (fstatat(fd, "a", &st, 0) != 0)
        return 35;
    if (st.st_atim.tv_sec < 1600000000 || st.st_mtim.tv_sec < 1600000000)
        return 36;

    if (close(file) != 0 || close(fd) != 0)
        return 37;
    cleanup();
    if (write(1, "ok\n", 3) != 3)
        return 38;
    return 0;
}
