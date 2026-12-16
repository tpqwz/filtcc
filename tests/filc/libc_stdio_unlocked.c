#include <stdio.h>
#include <unistd.h>

int main(void)
{
    const char *path = "/tmp/filtcc-stdio-unlocked";
    const char *outp = "/tmp/filtcc-stdio-ul-out";
    const char *inp = "/tmp/filtcc-stdio-ul-in";
    FILE *fp;
    int n;
    int (*fpu)(int, FILE *);
    int (*pcu)(int, FILE *);
    int (*fgu)(FILE *);
    int (*gcu)(FILE *);
    int (*flu)(FILE *);
    int (*feu)(FILE *);
    int (*fru)(FILE *);
    void (*clu)(FILE *);
    int (*fnu)(FILE *);
    int (*pchu)(int);
    int (*gchu)(void);
    int (*fpl)(int, FILE *);
    int (*pcl)(int, FILE *);
    int (*fgl)(FILE *);
    int (*gcl)(FILE *);

    fp = fopen(inp, "w");
    if (!fp || fputc('A', fp) != 'A')
        return 2;
    fclose(fp);

    fp = fopen(path, "w+");
    if (!fp)
        return 3;
    if (fputc('A', fp) != 'A' || fputc_unlocked('B', fp) != 'B')
        return 4;
    if (putc('C', fp) != 'C' || putc_unlocked('D', fp) != 'D')
        return 5;
    if (fseek(fp, 0, SEEK_SET) != 0)
        return 6;
    if (fgetc(fp) != 'A' || fgetc_unlocked(fp) != 'B')
        return 7;
    if (getc(fp) != 'C' || getc_unlocked(fp) != 'D')
        return 8;
    n = fileno(fp);
    if (n < 0 || fileno_unlocked(fp) != n)
        return 9;
    if (fflush(fp) != 0 || fflush_unlocked(fp) != 0)
        return 10;
    if (ferror(fp) || ferror_unlocked(fp))
        return 11;
    if (fseek(fp, 0, SEEK_END) != 0 || fgetc(fp) != -1)
        return 12;
    if (!feof(fp) || !feof_unlocked(fp) || ferror(fp) || ferror_unlocked(fp))
        return 13;
    clearerr(fp);
    if (feof(fp) || feof_unlocked(fp) || ferror(fp) || ferror_unlocked(fp))
        return 14;
    if (fgetc(fp) != -1)
        return 15;
    clearerr_unlocked(fp);
    if (feof(fp) || feof_unlocked(fp))
        return 16;

    fpu = fputc_unlocked;
    pcu = putc_unlocked;
    fgu = fgetc_unlocked;
    gcu = getc_unlocked;
    flu = fflush_unlocked;
    feu = feof_unlocked;
    fru = ferror_unlocked;
    clu = clearerr_unlocked;
    fnu = fileno_unlocked;
    fpl = fputc;
    pcl = putc;
    fgl = fgetc;
    gcl = getc;
    if (fseek(fp, 0, SEEK_SET) != 0)
        return 17;
    if (fpl('W', fp) != 'W' || fpu('X', fp) != 'X')
        return 18;
    if (pcl('Y', fp) != 'Y' || pcu('Z', fp) != 'Z')
        return 19;
    if (flu(fp) != 0 || fflush(fp) != 0)
        return 20;
    if (fnu(fp) != fileno(fp) || fnu(fp) < 0)
        return 21;
    if (fru(fp) || ferror(fp))
        return 22;
    if (fseek(fp, 0, SEEK_SET) != 0)
        return 23;
    if (fgl(fp) != 'W' || fgu(fp) != 'X' || gcl(fp) != 'Y' || gcu(fp) != 'Z')
        return 24;
    if (fseek(fp, 0, SEEK_END) != 0 || fgl(fp) != -1)
        return 25;
    if (!feu(fp) || fru(fp) || !feof(fp) || ferror(fp))
        return 26;
    clu(fp);
    if (feof(fp) || ferror(fp) || feu(fp) || fru(fp))
        return 27;
    fclose(fp);

    if (!freopen(outp, "w", stdout))
        return 28;
    pchu = putchar_unlocked;
    if (putchar_unlocked('P') != 'P' || pchu('Q') != 'Q')
        return 29;
    if (fflush_unlocked(stdout) != 0)
        return 30;
    fp = fopen(outp, "r");
    if (!fp || fgetc(fp) != 'P' || fgetc(fp) != 'Q')
        return 31;
    fclose(fp);

    if (!freopen(inp, "r", stdin))
        return 32;
    gchu = getchar_unlocked;
    if (getchar_unlocked() != 'A' || gchu() != -1)
        return 33;

    remove(path);
    remove(outp);
    remove(inp);
    if (write(1, "ok\n", 3) != 3)
        return 34;
    return 0;
}
