#include <errno.h>
#include <stdarg.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

static int sn(char *b, unsigned long n, const char *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = (int)vsnprintf(b, n, fmt, ap);
    va_end(ap);
    return r;
}

static int sscan(const char *s, const char *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = vsscanf(s, fmt, ap);
    va_end(ap);
    return r;
}

int main(void)
{
    char buf[32];
    char name[32];
    char neu[32];
    fpos_t pos;
    FILE *fp;
    int n = 0;
    int c;
    const char *path = "/tmp/filtcc-stdio-more";
    const char *path2 = "/tmp/filtcc-stdio-more2";
    const char *errp = "/tmp/filtcc-stdio-err";

    if (sn(buf, sizeof buf, "%d", 42) != 2 || strcmp(buf, "42") != 0)
        return 2;
    if (sn(buf, sizeof buf, "%s", "hi") != 2 || strcmp(buf, "hi") != 0)
        return 3;
    if (sscan("42", "%d", &n) != 1 || n != 42)
        return 4;
    fp = fopen(path, "w+");
    if (!fp)
        return 5;
    if (fputc('A', fp) != 'A' || fputs("bc\n", fp) < 0)
        return 6;
    if (fseek(fp, 0, 0) != 0)
        return 7;
    if (fgets(buf, (int)sizeof buf, fp) == 0 || strcmp(buf, "Abc\n") != 0)
        return 8;
    if (ungetc('Z', fp) != 'Z' || fgetc(fp) != 'Z')
        return 9;
    if (setvbuf(fp, 0, _IONBF, 0) != 0)
        return 10;
    if (setvbuf(fp, 0, 9, 0) == 0)
        return 11;
    if (fseek(fp, 0, 0) != 0 || fgetpos(fp, &pos) != 0)
        return 12;
    if (fgetc(fp) != 'A' || fsetpos(fp, &pos) != 0 || fgetc(fp) != 'A')
        return 13;
    fclose(fp);
    if (rename(path, path2) != 0)
        return 14;
    fp = fopen(path2, "r");
    if (!fp || fgetc(fp) != 'A')
        return 15;
    fp = freopen(path2, "r", fp);
    if (!fp || fgetc(fp) != 'A')
        return 16;
    fclose(fp);
    fp = tmpfile();
    if (!fp || fputc('Q', fp) != 'Q' || fseek(fp, 0, 0) != 0 || fgetc(fp) != 'Q')
        return 17;
    fclose(fp);
    if (tmpnam(name) != name || name[0] != '/')
        return 18;
    if (!freopen(errp, "w", stderr))
        return 19;
    errno = 2;
    perror("filtcc");
    fflush(stderr);
    fp = fopen(errp, "r");
    if (!fp || !fgets(buf, (int)sizeof buf, fp) || !strstr(buf, "filtcc"))
        return 20;
    fclose(fp);
    if (!freopen(path, "w", stdout))
        return 21;
    if (printf("%d", 7) != 1)
        return 22;
    fflush(stdout);
    fp = fopen(path, "r");
    c = fp ? fgetc(fp) : -1;
    if (c != '7')
        return 23;
    if (fp)
        fclose(fp);
    if (!freopen(path2, "r", stdin) || getchar() != 'A')
        return 24;
    remove(path);
    remove(path2);
    remove(errp);
    if (write(1, "ok\n", 3) != 3)
        return 25;
    return 0;
}
