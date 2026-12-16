#include <stdarg.h>
#include <stdio.h>
#include <wchar.h>
#include <unistd.h>

static int wsn(wchar_t *b, unsigned long n, const wchar_t *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = vswprintf(b, n, fmt, ap);
    va_end(ap);
    return r;
}

int main(void)
{
    FILE *fp;
    wchar_t wb[16];
    int n = 0;
    int c;
    const char *path = "/tmp/filtcc-wide-ok";

    fp = fopen(path, "w+");
    if (!fp)
        return 2;
    if (fwide(fp, 0) != 0)
        return 3;
    if (fwide(fp, 1) != 1 || fwide(fp, 0) != 1)
        return 4;
    if (fputwc(L'A', fp) != L'A' || fputwc(L'\n', fp) != L'\n')
        return 5;
    if (fseek(fp, 0, 0) != 0 || fgetwc(fp) != L'A')
        return 6;
    if (fgetws(wb, 8, fp) == 0 || wb[0] != L'\n' || wb[1] != 0)
        return 7;
    if (ungetwc(L'Z', fp) != L'Z' || getwc(fp) != L'Z')
        return 8;
    if (fwprintf(fp, L"%d", 42) != 2)
        return 9;
    if (fseek(fp, 0, 0) != 0)
        return 10;
    fclose(fp);
    fp = fopen(path, "r");
    if (!fp)
        return 11;
    /* skip the first line written above */
    while ((c = fgetc(fp)) >= 0 && c != '\n')
        ;
    if (fgetc(fp) != '4' || fgetc(fp) != '2')
        return 12;
    fclose(fp);
    if (swscanf(L"  -7x", L"%d", &n) != 1 || n != -7)
        return 13;
    if (wsn(wb, 8, L"%d", 5) != 1 || wb[0] != L'5' || wb[1] != 0)
        return 14;
    remove(path);
    if (write(1, "ok\n", 3) != 3)
        return 15;
    return 0;
}
