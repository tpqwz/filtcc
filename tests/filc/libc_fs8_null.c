#include <sys/statvfs.h>

/* A null path has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    struct statvfs st;

    statvfs(0, &st);
    return 0;
}
