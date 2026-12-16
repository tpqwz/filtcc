#include <sys/mman.h>

/* Protecting a prefix is not the whole object. */
int main(void)
{
    unsigned char *p;

    p = mmap(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (!p || p == (unsigned char *)-1)
        return 0;
    mprotect(p, 100, PROT_READ);
    return 0;
}
