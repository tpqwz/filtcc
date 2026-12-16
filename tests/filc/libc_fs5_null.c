#include <fcntl.h>

int renameat2(int oldfd, const char *old, int newfd, const char *newpath,
    unsigned flags);

/* A null path has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    renameat2(AT_FDCWD, 0, AT_FDCWD, "/tmp/filtcc-fs5-null", 0);
    return 0;
}
