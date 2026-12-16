#include <sys/stat.h>

/* Two bytes cannot hold a struct stat. Returning here is the wrong outcome. */
int main(void)
{
    char tiny[2];
    struct stat *st = (struct stat *)tiny;

    stat("/tmp", st);
    return 0;
}
