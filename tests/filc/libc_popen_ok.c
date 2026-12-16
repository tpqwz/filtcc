#include <errno.h>
#include <stdio.h>
#include <unistd.h>

/* A shell command read through a pipe, then closed with its status. */
int main(void)
{
    FILE *fp;
    FILE *(*op)(const char *, const char *);
    char buf[8];
    int n;
    int st;

    errno = 7;
    op = popen;
    fp = op("/bin/echo hi", "r");
    if (!fp)
        return 3;
    n = (int)fread(buf, 1, 3, fp);
    if (n != 3 || buf[0] != 'h' || buf[1] != 'i' || buf[2] != '\n' || errno != 7)
        return 4;
    st = pclose(fp);
    if ((st & 127) != 0 || ((st >> 8) & 255) != 0)
        return 5;
    errno = 7;
    fp = popen("/bin/cat >/dev/null", "w");
    if (!fp || errno != 7)
        return 6;
    if (fwrite("ab", 1, 2, fp) != 2)
        return 7;
    st = pclose(fp);
    if ((st & 127) != 0 || ((st >> 8) & 255) != 0)
        return 8;
    errno = 7;
    if (popen("/bin/true", "x") != 0 || errno != 22)
        return 9;
    if (write(1, "ok\n", 3) != 3)
        return 10;
    return 0;
}
