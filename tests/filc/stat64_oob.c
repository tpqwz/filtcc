#define _GNU_SOURCE
#include <sys/stat.h>

int main(void)
{
    char b[4];
    stat64("/etc/passwd", (struct stat64 *)b);
    return 0;
}
