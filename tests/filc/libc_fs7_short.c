#include <fcntl.h>
#include <sys/stat.h>

/* Two timespecs do not fit in two bytes. Returning here is the wrong outcome. */
int main(void)
{
    char tiny[2];

    tiny[0] = 0;
    tiny[1] = 0;
    utimensat(AT_FDCWD, "filtcc-fs7-no-such", (struct timespec *)tiny, 0);
    return 0;
}
