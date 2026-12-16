#include <sys/stat.h>

/* A null path has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    struct stat st;

    lstat(0, &st);
    return 0;
}
