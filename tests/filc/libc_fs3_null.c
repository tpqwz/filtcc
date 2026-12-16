#include <unistd.h>

/* A null target has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    symlink(0, "/tmp/filtcc-fs3-null");
    return 0;
}
