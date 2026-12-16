#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>

static void cleanup(void)
{
    unlink("filtcc-fs6/a");
    unlink("filtcc-fs6/sym");
    rmdir("filtcc-fs6");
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

/* Mode, owner, and size changes on a file this process creates. */
int main(void)
{
    struct stat st;
    char buf[4];
    int fd, file;
    unsigned uid, gid;
    int (*cm)(int, const char *, mode_t, int);
    int (*ow)(const char *, uid_t, gid_t);
    int (*lo)(const char *, uid_t, gid_t);
    int (*fo)(int, const char *, uid_t, gid_t, int);
    int (*tr)(const char *, off_t);

    if (chdir("/tmp") != 0)
        return 2;
    cleanup();
    if (mkdir("filtcc-fs6", 0700) != 0)
        return 3;
    fd = openat(AT_FDCWD, "filtcc-fs6", O_RDONLY | O_DIRECTORY, 0);
    if (fd < 3)
        return 4;
    file = openat(fd, "a", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file < 3 || write(file, "xy", 2) != 2 || close(file) != 0)
        return 5;
    if (fstatat(fd, "a", &st, 0) != 0)
        return 6;
    uid = st.st_uid;
    gid = st.st_gid;

    cm = fchmodat;
    if (cm(fd, "a", 0600, 0) != 0)
        return 7;
    if (fstatat(fd, "a", &st, 0) != 0 || (st.st_mode & 0777) != 0600
        || st.st_uid != uid || st.st_gid != gid)
        return 8;
    if (fchmodat(fd, "a", 0640, AT_SYMLINK_NOFOLLOW) != 0)
        return 9;
    if (fstatat(fd, "a", &st, 0) != 0 || (st.st_mode & 0777) != 0640)
        return 10;
    if (symlinkat("a", fd, "sym") != 0)
        return 11;
    errno = 7;
    if (fchmodat(fd, "sym", 0700, AT_SYMLINK_NOFOLLOW) != -1 || errno != 95)
        return 12;
    if (fstatat(fd, "a", &st, 0) != 0 || (st.st_mode & 0777) != 0640)
        return 13;

    ow = chown;
    if (ow("filtcc-fs6/a", (uid_t)-1, (gid_t)-1) != 0)
        return 14;
    if (fstatat(fd, "a", &st, 0) != 0 || st.st_uid != uid || st.st_gid != gid)
        return 15;
    errno = 7;
    if (chown("filtcc-fs6/a", 0, (gid_t)-1) != -1 || errno != 1)
        return 16;
    if (fstatat(fd, "a", &st, 0) != 0 || st.st_uid != uid)
        return 17;
    lo = lchown;
    if (lo("filtcc-fs6/sym", (uid_t)-1, (gid_t)-1) != 0)
        return 18;
    fo = fchownat;
    if (fo(fd, "a", (uid_t)-1, (gid_t)-1, 0) != 0)
        return 19;
    if (fchownat(fd, "sym", (uid_t)-1, (gid_t)-1, AT_SYMLINK_NOFOLLOW) != 0)
        return 20;
    if (fstatat(fd, "a", &st, 0) != 0 || st.st_uid != uid || st.st_gid != gid)
        return 21;
    errno = 7;
    if (fchownat(fd, "missing", (uid_t)-1, (gid_t)-1, 0) != -1 || errno != 2)
        return 22;

    tr = truncate;
    if (tr("filtcc-fs6/a", 4) != 0)
        return 23;
    if (fstatat(fd, "a", &st, 0) != 0 || st.st_size != 4)
        return 24;
    if (slurp(fd, "a", buf, 4) != 4 || buf[0] != 'x' || buf[1] != 'y'
        || buf[2] != 0 || buf[3] != 0)
        return 25;
    if (truncate("filtcc-fs6/a", 1) != 0)
        return 26;
    if (fstatat(fd, "a", &st, 0) != 0 || st.st_size != 1)
        return 27;
    if (slurp(fd, "a", buf, 4) != 1 || buf[0] != 'x')
        return 28;
    errno = 7;
    if (truncate("filtcc-fs6/a", -1) != -1 || errno != 22)
        return 29;
    if (fstatat(fd, "a", &st, 0) != 0 || st.st_size != 1)
        return 30;
    errno = 7;
    if (truncate("filtcc-fs6/missing", 1) != -1 || errno != 2)
        return 31;
    if (close(fd) != 0)
        return 32;
    cleanup();
    if (write(1, "ok\n", 3) != 3)
        return 33;
    return 0;
}
