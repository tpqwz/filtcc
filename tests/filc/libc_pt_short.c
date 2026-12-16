#include <unistd.h>

int ptsname_r(int fd, char *buf, size_t len);

/* Four bytes cannot hold a 64-byte slave path. Returning here is the wrong outcome. */
int main(void)
{
    char b[4];
    int i;

    for (i = 0; i < 4; i++)
        b[i] = 0;
    (void)ptsname_r(0, b, 64);
    return 0;
}
