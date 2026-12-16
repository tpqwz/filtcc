#include <sys/uio.h>
#include <unistd.h>

/* A null vector has no entries. Returning here is the wrong outcome. */
int main(void)
{
    (void)readv(-1, 0, 1);
    return 0;
}
