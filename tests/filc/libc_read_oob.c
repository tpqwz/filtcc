#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    char buf[4];
    int fd = open("/proc/self/exe", O_RDONLY, 0);
    if (fd < 0)
        return 2;
    return (int)read(fd, buf, 8);
}
