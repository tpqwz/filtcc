#include <time.h>

/* A struct tm does not fit in two bytes. Returning here is the wrong outcome. */
int main(void)
{
    time_t t = 0;
    char tiny[2];

    tiny[0] = 0;
    tiny[1] = 0;
    gmtime_r(&t, (struct tm *)tiny);
    return 0;
}
