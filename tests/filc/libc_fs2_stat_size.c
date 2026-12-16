#include <fcntl.h>
#include <sys/stat.h>

/* Two bytes cannot hold a struct stat. Returning here is the wrong outcome. */
int main(void)
{
    char tiny[2];
    struct stat *st = (struct stat *)tiny;

    fstatat(AT_FDCWD, "/tmp", st, 0);
    return 0;
}
