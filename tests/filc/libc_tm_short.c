#include <time.h>

/* A timespec does not fit in two bytes. Returning here is the wrong outcome. */
int main(void)
{
    char tiny[2];

    tiny[0] = 0;
    tiny[1] = 0;
    clock_gettime(CLOCK_REALTIME, (struct timespec *)tiny);
    return 0;
}
