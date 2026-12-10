#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

int main(void)
{
    int *a, *b;
    char c = 'x';
    if (errno != 0)
        return 2;
    a = __errno_location();
    errno = 7;
    if (write(1, "ok\n", 3) != 3 || errno != 7)
        return 3;
    if (open("/no/such/filtcc-errno", O_RDONLY, 0) != -2 || errno != ENOENT)
        return 4;
    if (close(-1) != -9 || errno != EBADF)
        return 5;
    if (lseek(-1, 0, 0) != -9 || errno != EBADF)
        return 6;
    if (write(-1, &c, 1) != -9 || errno != EBADF)
        return 7;
    b = __errno_location();
    if (a != b || *a != EBADF)
        return 8;
    return 0;
}
