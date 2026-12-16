#include <errno.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>

int main(void)
{
    char path[] = "/tmp/filtcc-libc-stdio";
    FILE *fp;
    int x, n, rc;
    char buf[16];
    unsigned char raw[8];
    long pos;

    remove(path);
    errno = 7;
    fp = fopen(path, "w");
    if (!fp || errno != 7)
        return 2;
    errno = 7;
    rc = fprintf(fp, "v=%d\n", 42);
    if (rc != 5 || errno != 7)
        return 3;
    errno = 7;
    if (fclose(fp) != 0 || errno != 7)
        return 4;
    errno = 7;
    fp = fopen(path, "rb");
    if (!fp || errno != 7)
        return 5;
    errno = 7;
    memset(raw, 0x5a, sizeof raw);
    rc = (int)fread(raw, 1, 8, fp);
    if (rc != 5 || errno != 7)
        return 6;
    if (raw[0] != 0x76 || raw[1] != 0x3d || raw[2] != 0x34
        || raw[3] != 0x32 || raw[4] != 0x0a || raw[5] != 0x5a)
        return 7;
    if (fclose(fp) != 0)
        return 8;
    errno = 7;
    fp = fopen(path, "r");
    if (!fp || errno != 7)
        return 9;
    x = -1;
    errno = 7;
    rc = fscanf(fp, "v=%d", &x);
    pos = ftell(fp);
    if (rc != 1 || x != 42 || pos != 4 || errno != 7)
        return 10;
    if (fclose(fp) != 0)
        return 11;
    errno = 7;
    memset(buf, 0x5a, sizeof buf);
    rc = sprintf(buf, "%d", 42);
    if (rc != 2 || buf[0] != '4' || buf[1] != '2' || buf[2] != 0 || errno != 7)
        return 12;
    errno = 7;
    x = -1;
    n = -1;
    rc = sscanf("42abc", "%d%n", &x, &n);
    if (rc != 1 || x != 42 || n != 2 || errno != 7)
        return 13;
    errno = 7;
    memset(buf, 0x5a, sizeof buf);
    rc = snprintf(buf, 2, "%d", 42);
    if (rc != 2 || buf[0] != '4' || buf[1] != 0 || (unsigned char)buf[2] != 0x5a
        || errno != 7)
        return 14;
    errno = 7;
    rc = snprintf(0, 0, "%d", 42);
    if (rc != 2 || errno != 7)
        return 15;
    errno = 7;
    if (remove(path) != 0 || errno != 7)
        return 16;
    if (write(1, "ok\n", 3) != 3)
        return 17;
    return 0;
}
