#include <unistd.h>

int ptsname_r(int fd, char *buf, size_t len);

/* A null path with a positive length is not an object. */
int main(void)
{
    (void)ptsname_r(0, 0, 8);
    return 0;
}
