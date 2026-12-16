#include <stdio.h>

/* The caller claims eight bytes for a two-byte object. */
int main(void)
{
    char tiny[2];
    char *p;
    unsigned long n;
    FILE *fp;
    long r;

    p = tiny;
    n = 8;
    fp = fopen("/tmp/filtcc-stdio-line-size", "w+");
    if (!fp)
        return 2;
    if (fputc('a', fp) != 'a' || fputc('\n', fp) != '\n' || fseek(fp, 0, SEEK_SET) != 0)
        return 3;
    r = getdelim(&p, &n, '\n', fp);
    (void)r;
    return 0;
}
