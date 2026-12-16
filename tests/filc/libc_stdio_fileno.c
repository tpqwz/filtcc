#include <stdio.h>
#include <unistd.h>

int open(const char *path, int flags, unsigned mode);

int main(void)
{
    const char *path = "/tmp/filtcc-stdio-fileno";
    const char *known = "/tmp/filtcc-stdio-fdopen";
    FILE *fp;
    int fd, n;
    int (*fil)(FILE *);
    int (*filu)(FILE *);
    int (*eo)(FILE *);
    int (*er)(FILE *);
    void (*cl)(FILE *);
    FILE *(*fdop)(int, const char *);

    fp = fopen(path, "w+");
    if (!fp)
        return 2;
    if (fputc('Q', fp) != 'Q')
        return 3;
    n = fileno(fp);
    if (n < 3 || fileno_unlocked(fp) != n)
        return 4;
    fil = fileno;
    filu = fileno_unlocked;
    if (fil(fp) != n || filu(fp) != n)
        return 5;
    if (fseek(fp, 0, SEEK_END) != 0 || fgetc(fp) != -1)
        return 6;
    if (!feof(fp) || ferror(fp))
        return 7;
    eo = feof;
    er = ferror;
    cl = clearerr;
    if (!eo(fp) || er(fp))
        return 8;
    clearerr(fp);
    if (feof(fp) || ferror(fp))
        return 9;
    if (fgetc(fp) != -1 || !eo(fp) || er(fp))
        return 10;
    cl(fp);
    if (feof(fp) || ferror(fp))
        return 11;
    fclose(fp);

    fp = fopen(known, "w");
    if (!fp || fputc('Z', fp) != 'Z')
        return 12;
    fclose(fp);
    fd = open(known, 0, 0);
    if (fd < 0)
        return 13;
    fp = fdopen(fd, "r");
    if (!fp || fgetc(fp) != 'Z')
        return 14;
    fclose(fp);
    fd = open(known, 0, 0);
    if (fd < 0)
        return 15;
    fdop = fdopen;
    fp = fdop(fd, "r");
    if (!fp || fgetc(fp) != 'Z')
        return 16;
    fclose(fp);
    remove(path);
    remove(known);
    if (write(1, "ok\n", 3) != 3)
        return 17;
    return 0;
}
