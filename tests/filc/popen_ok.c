#include <stdio.h>
#include <string.h>
#include <sys/wait.h>
int main(void)
{
    FILE *fp;
    FILE *(*fn)(const char *, const char *);
    char buf[16];
    int n;
    fp = popen("/bin/echo hi", "r");
    if (!fp)
        return 2;
    if (!fgets(buf, sizeof buf, fp))
        return 3;
    if (strcmp(buf, "hi\n") != 0)
        return 4;
    n = pclose(fp);
    if (!WIFEXITED(n) || WEXITSTATUS(n) != 0)
        return 5;
    fn = popen;
    fp = fn("/bin/echo yo", "r");
    if (!fp)
        return 6;
    if (!fgets(buf, sizeof buf, fp) || strcmp(buf, "yo\n") != 0)
        return 7;
    n = pclose(fp);
    if (!WIFEXITED(n) || WEXITSTATUS(n) != 0)
        return 8;
    return 0;
}
