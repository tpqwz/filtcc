#include <unistd.h>

/* The size claims more bytes than the object has. Returning here is the wrong outcome. */
int main(void)
{
    char tiny[2];

    readlink("/proc/self/exe", tiny, 80);
    return 0;
}
