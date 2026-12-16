#include <stdio.h>

/* Eight requested bytes do not fit in a two-byte array. */
int main(void)
{
    char buf[2];
    char pad[8];
    FILE *fp;
    unsigned long n;
    int i;

    fp = fopen("/tmp/filtcc-stdio-bulk-r", "w+");
    if (!fp)
        return 2;
    for (i = 0; i < 8; i++)
        pad[i] = (char)('a' + i);
    if (fwrite(pad, 1, 8, fp) != 8 || fseek(fp, 0, SEEK_SET) != 0)
        return 3;
    n = fread_unlocked(buf, 1, 8, fp);
    (void)n;
    return 0;
}
