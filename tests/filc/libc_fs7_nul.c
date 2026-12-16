#include <fcntl.h>
#include <sys/stat.h>

/* Four path bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    struct timespec ts[2];
    char path[4];

    path[0] = '/';
    path[1] = 't';
    path[2] = 'm';
    path[3] = 'p';
    ts[0].tv_sec = 1;
    ts[0].tv_nsec = 0;
    ts[1].tv_sec = 1;
    ts[1].tv_nsec = 0;
    utimensat(AT_FDCWD, path, ts, 0);
    return 0;
}
