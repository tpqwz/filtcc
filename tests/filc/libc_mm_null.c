#include <sys/mman.h>

/* A null mapping has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    munmap(0, 4096);
    return 0;
}
