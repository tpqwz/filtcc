#include <sys/uio.h>
#include <unistd.h>

/* A negative count is not a vector. Returning here is the wrong outcome. */
int main(void)
{
    (void)readv(-1, 0, -1);
    return 0;
}
