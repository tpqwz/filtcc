#include <errno.h>
#include <fcntl.h>
#include <limits.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <unistd.h>

char *canonicalize_file_name(const char *path);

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

static void cleanup(void)
{
    unlink("filtcc-fs3/a");
    unlink("filtcc-fs3/sym");
    unlink("filtcc-fs3/hard");
    unlink("filtcc-fs3/hardsym");
    unlink("filtcc-fs3/hardsrc");
    unlink("filtcc-fs3/broken");
    rmdir("filtcc-fs3");
}

/* Symlinks, hard links, and canonical paths under /tmp. */
int main(void)
{
    struct stat st, st2;
    char path[PATH_MAX], other[PATH_MAX], got[8];
    char *heap;
    int fd, file;
    long n;
    unsigned long ino;
    int (*sy)(const char *, const char *);
    int (*ln)(const char *, const char *);
    int (*la)(int, const char *, int, const char *, int);
    char *(*rp)(const char *, char *);
    char *(*cn)(const char *);

    if (chdir("/tmp") != 0)
        return 2;
    cleanup();
    rp = realpath;
    if (rp("/tmp", path) != path || path[0] != '/' || !ends(path, "tmp"))
        return 3;
    cn = canonicalize_file_name;
    heap = cn("/tmp");
    if (!heap || !same(heap, path))
        return 4;
    free(heap);

    if (mkdir("filtcc-fs3", 0700) != 0)
        return 5;
    file = openat(AT_FDCWD, "filtcc-fs3/a", O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (file < 3 || write(file, "xy", 2) != 2 || close(file) != 0)
        return 6;
    if (rp("filtcc-fs3/a", path) != path || !ends(path, "filtcc-fs3/a"))
        return 7;
    heap = canonicalize_file_name("filtcc-fs3/a");
    if (!heap || !same(heap, path))
        return 8;
    free(heap);

    sy = symlink;
    if (sy("a", "filtcc-fs3/sym") != 0)
        return 9;
    n = readlink("filtcc-fs3/sym", got, sizeof got);
    if (n != 1 || got[0] != 'a')
        return 10;
    if (lstat("filtcc-fs3/sym", &st) != 0 || !S_ISLNK(st.st_mode))
        return 11;
    if (stat("filtcc-fs3/a", &st) != 0 || !S_ISREG(st.st_mode) || st.st_size != 2)
        return 12;
    ino = st.st_ino;
    if (stat("filtcc-fs3/sym", &st2) != 0 || st2.st_ino != ino)
        return 13;

    ln = link;
    if (ln("filtcc-fs3/a", "filtcc-fs3/hard") != 0)
        return 14;
    if (stat("filtcc-fs3/hard", &st) != 0 || st.st_ino != ino || st.st_nlink < 2)
        return 15;

    fd = openat(AT_FDCWD, "filtcc-fs3", O_RDONLY | O_DIRECTORY, 0);
    if (fd < 3)
        return 16;
    la = linkat;
    if (la(fd, "sym", fd, "hardsym", 0) != 0)
        return 17;
    if (lstat("filtcc-fs3/sym", &st) != 0 || lstat("filtcc-fs3/hardsym", &st2) != 0
        || !S_ISLNK(st2.st_mode) || st2.st_ino != st.st_ino)
        return 18;
    if (linkat(fd, "sym", fd, "hardsrc", AT_SYMLINK_FOLLOW) != 0)
        return 19;
    if (stat("filtcc-fs3/hardsrc", &st) != 0 || !S_ISREG(st.st_mode) || st.st_ino != ino)
        return 20;
    if (close(fd) != 0)
        return 21;

    if (symlink("missing", "filtcc-fs3/broken") != 0)
        return 22;
    errno = 7;
    if (linkat(AT_FDCWD, "filtcc-fs3/broken", AT_FDCWD, "filtcc-fs3/nope",
            AT_SYMLINK_FOLLOW) != -1 || errno != 2)
        return 23;
    if (realpath("filtcc-fs3/sym", other) != other || !same(other, path))
        return 24;
    errno = 7;
    if (realpath("filtcc-fs3/broken", other) != 0 || errno != 2)
        return 25;
    errno = 7;
    if (symlink("a", "filtcc-fs3/sym") != -1 || errno != 17)
        return 26;
    errno = 7;
    if (link("filtcc-fs3/missing", "filtcc-fs3/x") != -1 || errno != 2)
        return 27;

    if (chdir("filtcc-fs3") != 0)
        return 28;
    if (realpath(".", other) != other || !ends(other, "filtcc-fs3"))
        return 29;
    if (chdir("/tmp") != 0)
        return 30;
    cleanup();
    if (write(1, "ok\n", 3) != 3)
        return 31;
    return 0;
}
