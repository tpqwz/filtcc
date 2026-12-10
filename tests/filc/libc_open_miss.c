#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    int fd = open("/no/such/filtcc-file", O_RDONLY, 0);
    if (fd != -2)
        return 2;
    if (close(-1) != -9)
        return 3;
    if (lseek(-1, 0, SEEK_SET) != -9)
        return 4;
    return 0;
}
