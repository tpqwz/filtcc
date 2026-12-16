#include <errno.h>
#include <fcntl.h>
#include <sys/uio.h>
#include <unistd.h>

/* Scatter reads and writes. A zero count does not touch its pointer. */
int main(void)
{
    char path[] = "/tmp/filtcc-iov1";
    char small[8];
    char x[2];
    char y[3];
    char p[2];
    char q[2];
    struct iovec iv[2];
    struct iovec z;
    int fd;
    ssize_t n;
    ssize_t (*wr)(int, const struct iovec *, int);
    ssize_t (*pr)(int, void *, size_t, off_t);
    long at;

    small[0] = 0;
    fd = open(path, O_RDWR | O_CREAT | O_TRUNC, 0600);
    if (fd < 0)
        return 2;
    errno = 7;
    if (pread(-1, small, 1, 0) != -1 || errno != 9)
        return 3;
    errno = 7;
    if (pread(fd, small, 1, -1) != -1 || errno != 22)
        return 4;
    errno = 7;
    if (readv(fd, 0, 0) != 0 || errno != 7)
        return 5;
    z.iov_base = 0;
    z.iov_len = 0;
    if (writev(fd, &z, 1) != 0 || errno != 7)
        return 6;
    iv[0].iov_base = (void *)"he";
    iv[0].iov_len = 2;
    iv[1].iov_base = (void *)"llo";
    iv[1].iov_len = 3;
    wr = writev;
    n = wr(fd, iv, 2);
    if (n != 5 || errno != 7)
        return 7;
    if (lseek(fd, 0, SEEK_SET) != 0)
        return 8;
    iv[0].iov_base = x;
    iv[0].iov_len = 2;
    iv[1].iov_base = y;
    iv[1].iov_len = 3;
    n = readv(fd, iv, 2);
    if (n != 5 || x[0] != 'h' || x[1] != 'e' || y[0] != 'l' || y[1] != 'l'
        || y[2] != 'o')
        return 9;
    if (lseek(fd, 0, SEEK_SET) != 0)
        return 10;
    pr = pread;
    n = pr(fd, small, 2, 1);
    at = lseek(fd, 0, SEEK_CUR);
    if (n != 2 || small[0] != 'e' || small[1] != 'l' || at != 0 || errno != 7)
        return 11;
    if (pwrite(fd, "XY", 2, 0) != 2 || errno != 7)
        return 12;
    at = lseek(fd, 0, SEEK_CUR);
    n = pread(fd, small, 2, 0);
    if (n != 2 || small[0] != 'X' || small[1] != 'Y' || at != 0)
        return 13;
    iv[0].iov_base = (void *)"pq";
    iv[0].iov_len = 2;
    iv[1].iov_base = (void *)"rst";
    iv[1].iov_len = 3;
    if (pwritev(fd, iv, 2, 0) != 5 || errno != 7)
        return 14;
    at = lseek(fd, 0, SEEK_CUR);
    iv[0].iov_base = p;
    iv[0].iov_len = 2;
    iv[1].iov_base = q;
    iv[1].iov_len = 2;
    n = preadv(fd, iv, 2, 1);
    if (n != 4 || p[0] != 'q' || p[1] != 'r' || q[0] != 's' || q[1] != 't'
        || at != 0)
        return 15;
    if (close(fd) != 0)
        return 16;
    if (unlink(path) != 0)
        return 17;
    if (write(1, "ok\n", 3) != 3)
        return 18;
    return 0;
}
