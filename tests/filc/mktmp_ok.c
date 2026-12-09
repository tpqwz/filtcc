#include <stdlib.h>
#include <string.h>
#include <unistd.h>
int mkostemp(char *template, int flags);
int mkstemps(char *template, int suffixlen);
int mkostemps(char *template, int suffixlen, int flags);
int main(void)
{
    char a[] = "/tmp/filc_mo_XXXXXX";
    char b[] = "/tmp/filc_ms_XXXXXX.suf";
    char c[] = "/tmp/filc_mt_XXXXXX.suf";
    int fd;
    int (*fn)(char *, int);
    fd = mkostemp(a, 0);
    if (fd < 0 || strncmp(a, "/tmp/filc_mo_", 12) != 0)
        return 2;
    close(fd);
    unlink(a);
    fd = mkstemps(b, 4);
    if (fd < 0 || strncmp(b, "/tmp/filc_ms_", 12) != 0
        || strcmp(b + strlen(b) - 4, ".suf") != 0)
        return 3;
    close(fd);
    unlink(b);
    fd = mkostemps(c, 4, 0);
    if (fd < 0 || strcmp(c + strlen(c) - 4, ".suf") != 0)
        return 4;
    close(fd);
    unlink(c);
    memcpy(a, "/tmp/filc_mo_XXXXXX", 19);
    fn = mkostemp;
    fd = fn(a, 0);
    if (fd < 0 || strncmp(a, "/tmp/filc_mo_", 12) != 0)
        return 5;
    close(fd);
    unlink(a);
    return 0;
}
