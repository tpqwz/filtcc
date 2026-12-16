#include <sys/mman.h>

/* A store after dropping write permission is the wrong outcome. */
int main(void)
{
    unsigned char *p;

    p = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (!p || p == (unsigned char *)-1)
        return 0;
    if (mprotect(p, 4096, PROT_READ) != 0)
        return 0;
    p[0] = 0x11;
    return 0;
}
