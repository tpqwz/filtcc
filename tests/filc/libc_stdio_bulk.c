#include <stdio.h>
#include <unistd.h>

int main(void)
{
    const char *path = "/tmp/filtcc-stdio-bulk";
    FILE *fp;
    char buf[8];
    unsigned long n, m;
    unsigned long (*rd)(void *, unsigned long, unsigned long, FILE *);
    unsigned long (*wr)(const void *, unsigned long, unsigned long, FILE *);

    fp = fopen(path, "w+");
    if (!fp)
        return 2;
    if (fwrite("AB", 1, 2, fp) != 2)
        return 3;
    if (fwrite_unlocked("CD", 1, 2, fp) != 2)
        return 4;
    if (fseek(fp, 0, SEEK_SET) != 0)
        return 5;
    if (fread(buf, 1, 2, fp) != 2 || buf[0] != 'A' || buf[1] != 'B')
        return 6;
    if (fread_unlocked(buf, 1, 2, fp) != 2 || buf[0] != 'C' || buf[1] != 'D')
        return 7;

    wr = fwrite_unlocked;
    rd = fread_unlocked;
    if (fseek(fp, 0, SEEK_SET) != 0)
        return 8;
    if (wr("WX", 1, 2, fp) != 2)
        return 9;
    if (fseek(fp, 0, SEEK_SET) != 0)
        return 10;
    if (rd(buf, 1, 2, fp) != 2 || buf[0] != 'W' || buf[1] != 'X')
        return 11;
    if (fwrite("YZ", 1, 2, fp) != 2)
        return 12;
    if (fseek(fp, 2, SEEK_SET) != 0)
        return 13;
    n = fread(buf, 1, 4, fp);
    if (n != 2 || buf[0] != 'Y' || buf[1] != 'Z' || !feof(fp) || ferror(fp))
        return 14;
    clearerr(fp);
    if (fseek(fp, 2, SEEK_SET) != 0)
        return 15;
    m = rd(buf, 1, 4, fp);
    if (m != n || buf[0] != 'Y' || buf[1] != 'Z' || !feof(fp) || ferror(fp))
        return 16;
    clearerr(fp);
    if (fread_unlocked(buf, 0, 4, fp) != 0 || fwrite_unlocked(buf, 1, 0, fp) != 0)
        return 17;
    if (feof(fp) || ferror(fp))
        return 18;
    fclose(fp);
    remove(path);
    if (write(1, "ok\n", 3) != 3)
        return 19;
    return 0;
}
