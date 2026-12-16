#include <sys/statvfs.h>

/* Four path bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    struct statvfs st;
    char path[4];

    path[0] = '/';
    path[1] = 't';
    path[2] = 'm';
    path[3] = 'p';
    statvfs(path, &st);
    return 0;
}
