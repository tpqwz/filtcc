#include <stdio.h>
#include <unistd.h>

/* Seek, tell, then read the byte now under the position. */
static int move(FILE *fp, long off, int whence, long pos, int byte,
    int (*sk)(FILE *, long, int), long (*tl)(FILE *), int (*gc)(FILE *))
{
    if (sk(fp, off, whence) != 0)
        return 0;
    if (tl(fp) != pos)
        return 0;
    if (gc(fp) != byte)
        return 0;
    return 1;
}

int main(void)
{
    const char *path = "/tmp/filtcc-stdio-fseeko";
    FILE *fp;
    int (*sk)(FILE *, long, int);
    long (*tl)(FILE *);
    int (*gc)(FILE *);

    fp = fopen(path, "w+");
    if (!fp)
        return 2;
    if (fputc('A', fp) != 'A' || fputc('B', fp) != 'B')
        return 3;
    if (!move(fp, 0, SEEK_SET, 0, 'A', fseeko, ftello, fgetc))
        return 4;
    if (!move(fp, -1, SEEK_CUR, 0, 'A', fseeko, ftello, fgetc))
        return 5;
    if (!move(fp, -1, SEEK_END, 1, 'B', fseeko, ftello, fgetc))
        return 6;
    sk = fseeko;
    tl = ftello;
    gc = fgetc;
    if (!move(fp, 1, SEEK_SET, 1, 'B', sk, tl, gc))
        return 7;
    if (!move(fp, -1, SEEK_CUR, 1, 'B', sk, tl, gc))
        return 8;
    if (!move(fp, -2, SEEK_CUR, 0, 'A', sk, tl, gc))
        return 9;
    if (!move(fp, -2, SEEK_END, 0, 'A', sk, tl, gc))
        return 10;
    fclose(fp);
    remove(path);
    if (write(1, "ok\n", 3) != 3)
        return 11;
    return 0;
}
