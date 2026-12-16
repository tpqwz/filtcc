#include <sys/mman.h>

/* A prefix of a mapping is not the whole object. */
int main(void)
{
    unsigned char *p;

    p = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (!p || p == (unsigned char *)-1)
        return 0;
    munmap(p, 100);
    return 0;
}
