#include <sys/statvfs.h>

/* A statvfs result does not fit in two bytes. Returning is the wrong outcome. */
int main(void)
{
    char tiny[2];

    tiny[0] = 0;
    tiny[1] = 0;
    statvfs("filtcc-fs8-no-such", (struct statvfs *)tiny);
    return 0;
}
