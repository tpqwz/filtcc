#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

int renameat2(int oldfd, const char *old, int newfd, const char *newpath,
    unsigned flags);

#define RENAME_NOREPLACE 1
#define RENAME_EXCHANGE 2

static void cleanup(void)
{
    unlink("filtcc-fs5/a");
    unlink("filtcc-fs5/b");
    unlink("filtcc-fs5/c");
    unlink("filtcc-fs5/d");
    unlink("filtcc-fs5/e");
    unlink("filtcc-fs5/f");
    unlink("filtcc-fs5/sub/a");
    unlink("filtcc-fs5/sub2/a");
    rmdir("filtcc-fs5/sub");
    rmdir("filtcc-fs5/sub2");
    rmdir("filtcc-fs5");
}

static int slurp(int dirfd, const char *name, char *buf, int n)
{
    int fd = openat(dirfd, name, O_RDONLY, 0);
    int got;

    if (fd < 0)
        return -1;
    got = (int)read(fd, buf, (unsigned long)n);
    close(fd);
    return got;
}

static int put(int dirfd, const char *name, const char *text, int n)
{
    int fd = openat(dirfd, name, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (fd < 3 || write(fd, text, (unsigned long)n) != n || close(fd) != 0)
        return -1;
    return 0;
}

/* renameat2 flags on a directory this process creates. */
int main(void)
{
    struct stat st;
    char buf[4];
    int fd, sub, sub2;
    unsigned long ino_e, ino_f;
    int (*mv)(int, const char *, int, const char *, unsigned);

    if (chdir("/tmp") != 0)
        return 2;
    cleanup();
    if (mkdir("filtcc-fs5", 0700) != 0)
        return 3;
    fd = openat(AT_FDCWD, "filtcc-fs5", O_RDONLY | O_DIRECTORY, 0);
    if (fd < 3)
        return 4;
    if (put(fd, "a", "xy", 2) != 0 || put(fd, "b", "zz", 2) != 0)
        return 5;

    mv = renameat2;
    errno = 7;
    if (mv(fd, "a", fd, "b", RENAME_NOREPLACE) != -1 || errno != 17)
        return 6;
    if (slurp(fd, "a", buf, 4) != 2 || buf[0] != 'x' || buf[1] != 'y')
        return 7;
    if (slurp(fd, "b", buf, 4) != 2 || buf[0] != 'z' || buf[1] != 'z')
        return 8;
    if (renameat2(fd, "a", fd, "c", RENAME_NOREPLACE) != 0)
        return 9;
    errno = 7;
    if (access("filtcc-fs5/a", F_OK) != -1 || errno != 2)
        return 10;
    if (slurp(fd, "c", buf, 4) != 2 || buf[0] != 'x')
        return 11;

    if (renameat2(fd, "c", fd, "b", 0) != 0)
        return 12;
    errno = 7;
    if (access("filtcc-fs5/c", F_OK) != -1 || errno != 2)
        return 13;
    if (slurp(fd, "b", buf, 4) != 2 || buf[0] != 'x' || buf[1] != 'y')
        return 14;

    if (put(fd, "e", "ab", 2) != 0 || put(fd, "f", "cd", 2) != 0)
        return 15;
    if (fstatat(fd, "e", &st, 0) != 0)
        return 16;
    ino_e = st.st_ino;
    if (fstatat(fd, "f", &st, 0) != 0)
        return 17;
    ino_f = st.st_ino;
    if (renameat2(fd, "e", fd, "f", RENAME_EXCHANGE) != 0)
        return 18;
    if (fstatat(fd, "e", &st, 0) != 0 || st.st_ino != ino_f)
        return 19;
    if (fstatat(fd, "f", &st, 0) != 0 || st.st_ino != ino_e)
        return 20;
    if (slurp(fd, "e", buf, 4) != 2 || buf[0] != 'c' || buf[1] != 'd')
        return 21;
    if (slurp(fd, "f", buf, 4) != 2 || buf[0] != 'a' || buf[1] != 'b')
        return 22;

    if (mkdir("filtcc-fs5/sub", 0700) != 0 || mkdir("filtcc-fs5/sub2", 0700) != 0)
        return 23;
    sub = openat(fd, "sub", O_RDONLY | O_DIRECTORY, 0);
    sub2 = openat(fd, "sub2", O_RDONLY | O_DIRECTORY, 0);
    if (sub < 3 || sub2 < 3 || put(sub, "a", "pq", 2) != 0)
        return 24;
    if (renameat2(sub, "a", sub2, "a", 0) != 0)
        return 25;
    errno = 7;
    if (access("filtcc-fs5/sub/a", F_OK) != -1 || errno != 2)
        return 26;
    if (slurp(sub2, "a", buf, 4) != 2 || buf[0] != 'p' || buf[1] != 'q')
        return 27;
    if (close(sub) != 0 || close(sub2) != 0)
        return 28;

    errno = 7;
    if (renameat2(fd, "e", fd, "nope", RENAME_EXCHANGE) != -1 || errno != 2)
        return 29;
    errno = 7;
    if (renameat2(fd, "e", fd, "g", 0x400000) != -1 || errno != 22)
        return 30;
    if (slurp(fd, "e", buf, 4) != 2 || buf[0] != 'c')
        return 31;
    errno = 7;
    if (renameat2(fd, "missing", fd, "z", 0) != -1 || errno != 2)
        return 32;
    if (close(fd) != 0)
        return 33;
    cleanup();
    if (write(1, "ok\n", 3) != 3)
        return 34;
    return 0;
}
