#include <unistd.h>
int ptsname_r(int fd, char *buf, size_t buflen);
int main(void)
{
    char b[4];
    (void)ptsname_r(0, b, 64);
    return 0;
}
