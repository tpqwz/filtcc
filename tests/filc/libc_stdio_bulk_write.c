#include <stdio.h>

/* Eight requested bytes do not fit in a two-byte array. */
int main(void)
{
    char buf[2];
    FILE *fp;
    unsigned long n;

    buf[0] = 'A';
    buf[1] = 'B';
    fp = fopen("/tmp/filtcc-stdio-bulk-w", "w");
    if (!fp)
        return 2;
    n = fwrite_unlocked(buf, 1, 8, fp);
    (void)n;
    return 0;
}
