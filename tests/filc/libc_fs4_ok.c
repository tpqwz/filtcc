#include <errno.h>
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>

static void cleanup(void)
{
    unlink("filtcc-fs4/a");
    unlink("filtcc-fs4/b");
    unlink("filtcc-fs4/c");
    unlink("filtcc-fs4/d");
    unlink("filtcc-fs4/e");
    unlink("filtcc-fs4/sub/a");
    unlink("filtcc-fs4/sub2/a");
    unlink("filtcc-fs4/sym");
    unlink("filtcc-fs4/sym2");
    rmdir("filtcc-fs4/sub");
    rmdir("filtcc-fs4/sub2");
    rmdir("filtcc-fs4/oldsub");
    rmdir("filtcc-fs4");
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

/* Rename and symlinkat on a directory this process creates. */
int main(void)
{
    struct stat st;
    char buf[4], got[8];
    int fd, sub, sub2, file;
    long n;
    int (*rn)(const char *, const char *);
    int (*ra)(int, const char *, int, const char *);
    int (*sy)(const char *, int, const char *);

    if (chdir("/tmp") != 0)
        return 2;
    cleanup();
    if (mkdir("filtcc-fs4", 0700) != 0)
        return 3;
    fd = openat(AT_FDCWD, "filtcc-fs4", O_RDONLY | O_DIRECTORY, 0);
    if (fd < 3)
        return 4;
    file = openat(fd, "a", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file < 3 || write(file, "xy", 2) != 2 || close(file) != 0)
        return 5;

    rn = rename;
    if (rn("filtcc-fs4/a", "filtcc-fs4/b") != 0)
        return 6;
    errno = 7;
    if (access("filtcc-fs4/a", F_OK) != -1 || errno != 2)
        return 7;
    if (slurp(fd, "b", buf, 4) != 2 || buf[0] != 'x' || buf[1] != 'y')
        return 8;
    file = openat(fd, "c", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file < 3 || write(file, "zz", 2) != 2 || close(file) != 0)
        return 9;
    if (rename("filtcc-fs4/b", "filtcc-fs4/c") != 0)
        return 10;
    errno = 7;
    if (access("filtcc-fs4/b", F_OK) != -1 || errno != 2)
        return 11;
    if (slurp(fd, "c", buf, 4) != 2 || buf[0] != 'x' || buf[1] != 'y')
        return 12;

    if (mkdir("filtcc-fs4/sub", 0700) != 0 || mkdir("filtcc-fs4/sub2", 0700) != 0)
        return 13;
    sub = openat(fd, "sub", O_RDONLY | O_DIRECTORY, 0);
    sub2 = openat(fd, "sub2", O_RDONLY | O_DIRECTORY, 0);
    if (sub < 3 || sub2 < 3)
        return 14;
    file = openat(sub, "a", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file < 3 || write(file, "pq", 2) != 2 || close(file) != 0)
        return 15;
    ra = renameat;
    if (ra(sub, "a", sub2, "a") != 0)
        return 16;
    errno = 7;
    if (access("filtcc-fs4/sub/a", F_OK) != -1 || errno != 2)
        return 17;
    if (slurp(sub2, "a", buf, 4) != 2 || buf[0] != 'p' || buf[1] != 'q')
        return 18;
    if (close(sub) != 0 || close(sub2) != 0)
        return 19;
    if (rename("filtcc-fs4/sub", "filtcc-fs4/oldsub") != 0)
        return 20;
    if (stat("filtcc-fs4/oldsub", &st) != 0 || !S_ISDIR(st.st_mode))
        return 21;
    errno = 7;
    if (access("filtcc-fs4/sub", F_OK) != -1 || errno != 2)
        return 22;
    if (rename("filtcc-fs4/oldsub", "filtcc-fs4/sub") != 0)
        return 23;

    sy = symlinkat;
    if (sy("b-text", fd, "sym") != 0)
        return 24;
    n = readlinkat(fd, "sym", got, sizeof got);
    if (n != 6 || got[0] != 'b' || got[1] != '-' || got[5] != 't')
        return 25;
    if (lstat("filtcc-fs4/sym", &st) != 0 || !S_ISLNK(st.st_mode))
        return 26;
    if (renameat(fd, "sym", fd, "sym2") != 0)
        return 27;
    n = readlink("filtcc-fs4/sym2", got, sizeof got);
    if (n != 6 || got[0] != 'b')
        return 28;
    errno = 7;
    if (access("filtcc-fs4/sym", F_OK) != -1 || errno != 2)
        return 29;

    errno = 7;
    if (rename("filtcc-fs4/missing", "filtcc-fs4/x") != -1 || errno != 2)
        return 30;
    errno = 7;
    if (renameat(fd, "missing", fd, "x") != -1 || errno != 2)
        return 31;
    errno = 7;
    if (symlinkat("z", fd, "sym2") != -1 || errno != 17)
        return 32;
    if (close(fd) != 0)
        return 33;
    cleanup();
    if (write(1, "ok\n", 3) != 3)
        return 34;
    return 0;
}
