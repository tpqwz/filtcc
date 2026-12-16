#include <fcntl.h>

int renameat2(int oldfd, const char *old, int newfd, const char *newpath,
    unsigned flags);

/* Four path bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    char path[4];

    path[0] = '/';
    path[1] = 't';
    path[2] = 'm';
    path[3] = 'p';
    renameat2(AT_FDCWD, path, AT_FDCWD, "/tmp/filtcc-fs5-nul", 0);
    return 0;
}
