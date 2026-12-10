#include <errno.h>
#include <fcntl.h>

int main(void)
{
    errno = 0;
    if (open("/no/such/filtcc-errno", O_RDONLY) != -1)
        return 2;
    if (errno != ENOENT)
        return 3;
    return 0;
}
