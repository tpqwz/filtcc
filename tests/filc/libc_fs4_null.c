#include <fcntl.h>
#include <unistd.h>

/* A null target has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    symlinkat(0, AT_FDCWD, "/tmp/filtcc-fs4-null");
    return 0;
}
