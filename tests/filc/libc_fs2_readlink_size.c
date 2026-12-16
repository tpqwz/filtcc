#include <fcntl.h>
#include <unistd.h>

/* The size claims more bytes than the object has. Returning here is the wrong outcome. */
int main(void)
{
    char tiny[2];

    readlinkat(AT_FDCWD, "/proc/self/exe", tiny, 80);
    return 0;
}
