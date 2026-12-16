#include <time.h>

char *strptime(const char *, const char *, struct tm *);

/* Four source bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    struct tm tm;
    char src[4];

    src[0] = '1';
    src[1] = '9';
    src[2] = '7';
    src[3] = '0';
    strptime(src, "%Y", &tm);
    return 0;
}
