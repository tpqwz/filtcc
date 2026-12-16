#include <sys/uio.h>
#include <unistd.h>

/* The source is shorter than the stated length. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];
    struct iovec iov;

    buf[0] = 'a';
    buf[1] = 'b';
    buf[2] = 'c';
    buf[3] = 'd';
    iov.iov_base = buf;
    iov.iov_len = 5;
    (void)writev(-1, &iov, 1);
    return 0;
}
