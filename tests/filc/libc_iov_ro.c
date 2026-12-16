#include <sys/uio.h>
#include <unistd.h>

/* A read into a literal is a write. Returning here is the wrong outcome. */
int main(void)
{
    struct iovec iov;

    iov.iov_base = (void *)"abcd";
    iov.iov_len = 4;
    (void)readv(-1, &iov, 1);
    return 0;
}
