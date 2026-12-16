#include <fcntl.h>
#include <stdio.h>

/* Four path bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    char path[4];

    path[0] = '/';
    path[1] = 't';
    path[2] = 'm';
    path[3] = 'p';
    renameat(AT_FDCWD, path, AT_FDCWD, "/tmp/filtcc-fs4-nul");
    return 0;
}
