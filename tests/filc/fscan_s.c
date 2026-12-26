#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    char path[64];
    char b[8];
    FILE *fp;
    int n;

    snprintf(path, sizeof path, "/tmp/filc-fscan-s-%d", (int)getpid());
    fp = fopen(path, "w");
    if (!fp)
        return 1;
    if (fprintf(fp, "hi there") < 0)
        return 2;
    fclose(fp);
    fp = fopen(path, "r");
    if (!fp)
        return 3;
    n = fscanf(fp, "%s", b);
    fclose(fp);
    remove(path);
    if (n != 1 || strcmp(b, "hi") != 0)
        return 4;
    return 0;
}
