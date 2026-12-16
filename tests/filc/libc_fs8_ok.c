#include <errno.h>
#include <fcntl.h>
#include <sys/statvfs.h>
#include <unistd.h>

static void cleanup(void)
{
    unlink("filtcc-fs8/a");
    rmdir("filtcc-fs8");
}

static void clear(struct statvfs *v)
{
    v->f_bsize = 0;
    v->f_frsize = 0;
    v->f_blocks = 0;
    v->f_bfree = 0;
    v->f_bavail = 0;
    v->f_files = 0;
    v->f_ffree = 1;
    v->f_favail = 0;
    v->f_fsid = 0;
    v->f_flag = 0;
    v->f_namemax = 0;
    v->f_type = 0;
}

/* Filesystem counts for a directory this process creates. */
int main(void)
{
    struct statvfs dir, filev, fdv;
    int fd, file;
    int (*sv)(const char *, struct statvfs *);
    int (*fv)(int, struct statvfs *);

    if (chdir("/tmp") != 0)
        return 2;
    cleanup();
    if (mkdir("filtcc-fs8", 0700) != 0)
        return 3;
    fd = openat(AT_FDCWD, "filtcc-fs8", O_RDONLY | O_DIRECTORY, 0);
    if (fd < 3)
        return 4;
    file = openat(fd, "a", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file < 3 || write(file, "xy", 2) != 2 || close(file) != 0)
        return 5;

    clear(&dir);
    sv = statvfs;
    if (sv("filtcc-fs8", &dir) != 0)
        return 6;
    if (dir.f_bsize < 512 || dir.f_frsize < 512)
        return 7;
    if (dir.f_blocks == 0 || dir.f_namemax < 8 || dir.f_type == 0)
        return 8;
    if (dir.f_ffree != dir.f_favail)
        return 9;

    file = openat(fd, "a", O_RDONLY, 0);
    if (file < 3)
        return 10;
    clear(&filev);
    if (statvfs("filtcc-fs8/a", &filev) != 0)
        return 11;
    if (filev.f_bsize != dir.f_bsize || filev.f_frsize != dir.f_frsize)
        return 12;
    if (filev.f_namemax != dir.f_namemax || filev.f_fsid != dir.f_fsid)
        return 13;
    if (filev.f_flag != dir.f_flag || filev.f_type != dir.f_type)
        return 14;
    if (filev.f_ffree != filev.f_favail || filev.f_blocks == 0)
        return 15;

    clear(&fdv);
    fv = fstatvfs;
    if (fv(file, &fdv) != 0)
        return 16;
    if (fdv.f_bsize != dir.f_bsize || fdv.f_frsize != dir.f_frsize)
        return 17;
    if (fdv.f_namemax != dir.f_namemax || fdv.f_fsid != dir.f_fsid)
        return 18;
    if (fdv.f_flag != dir.f_flag || fdv.f_type != dir.f_type)
        return 19;
    if (fdv.f_ffree != fdv.f_favail || fdv.f_blocks == 0)
        return 20;

    clear(&fdv);
    if (fstatvfs(fd, &fdv) != 0)
        return 21;
    if (fdv.f_fsid != dir.f_fsid || fdv.f_namemax != dir.f_namemax)
        return 22;

    errno = 7;
    if (statvfs("filtcc-fs8/missing", &dir) != -1 || errno != 2)
        return 23;
    errno = 7;
    if (fstatvfs(-1, &fdv) != -1 || errno != 9)
        return 24;

    if (close(file) != 0 || close(fd) != 0)
        return 25;
    cleanup();
    if (write(1, "ok\n", 3) != 3)
        return 26;
    return 0;
}
