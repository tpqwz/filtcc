#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    char path[] = "/tmp/filtcc-libc-io";
    char buf[8];
    int fd;
    long n;
    fd = open(path, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
        return 2;
    if (write(fd, "hi", 2) != 2)
        return 3;
    if (read(fd, buf, 0) != 0)
        return 4;
    if (lseek(fd, 0, SEEK_SET) != 0)
        return 5;
    n = read(fd, buf, 2);
    if (n != 2 || buf[0] != 'h' || buf[1] != 'i')
        return 6;
    if (close(fd) != 0)
        return 7;
    if (write(1, "hi", 2) != 2)
        return 8;
    return 0;
}
