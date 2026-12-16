#include <stdio.h>
#include <unistd.h>

int main(void)
{
    const char *path = "/tmp/filtcc-stdio-getline";
    FILE *fp;
    char *line;
    unsigned long n;
    long (*gl)(char **, unsigned long *, FILE *);
    long (*gd)(char **, unsigned long *, int, FILE *);

    fp = fopen(path, "w+");
    if (!fp)
        return 2;
    if (fputc('a', fp) != 'a' || fputc('b', fp) != 'b' || fputc('\n', fp) != '\n')
        return 3;
    if (fputc('c', fp) != 'c' || fputc('d', fp) != 'd' || fputc('e', fp) != 'e'
        || fputc('f', fp) != 'f' || fputc('\n', fp) != '\n')
        return 4;
    if (fseek(fp, 0, SEEK_SET) != 0)
        return 5;
    line = 0;
    n = 0;
    if (getline(&line, &n, fp) != 3 || !line || line[0] != 'a' || line[1] != 'b'
        || line[2] != '\n' || line[3] != 0)
        return 6;
    if (getdelim(&line, &n, '\n', fp) != 5 || line[0] != 'c' || line[1] != 'd'
        || line[2] != 'e' || line[3] != 'f' || line[4] != '\n' || line[5] != 0)
        return 7;
    if (getline(&line, &n, fp) != -1 || !feof(fp) || ferror(fp))
        return 8;

    if (fseek(fp, 0, SEEK_SET) != 0)
        return 9;
    clearerr(fp);
    gl = getline;
    gd = getdelim;
    if (gl(&line, &n, fp) != 3 || line[0] != 'a' || line[1] != 'b'
        || line[2] != '\n' || line[3] != 0)
        return 10;
    if (gd(&line, &n, '\n', fp) != 5 || line[0] != 'c' || line[4] != '\n'
        || line[5] != 0)
        return 11;
    if (gl(&line, &n, fp) != -1 || !feof(fp) || ferror(fp))
        return 12;
    fclose(fp);
    remove(path);
    if (write(1, "ok\n", 3) != 3)
        return 13;
    return 0;
}
