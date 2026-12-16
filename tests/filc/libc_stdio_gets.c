#include <stdio.h>

int main(void)
{
    char buf[2];
    FILE *fp;
    const char *path = "/tmp/filtcc-stdio-gets";

    fp = fopen(path, "w+");
    if (!fp)
        return 2;
    fputs("hello\n", fp);
    fseek(fp, 0, 0);
    fgets(buf, 8, fp);
    fclose(fp);
    remove(path);
    return 0;
}
