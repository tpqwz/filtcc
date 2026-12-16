#include <sys/random.h>

/* Four bytes cannot hold 64 random bytes. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];
    int i;

    for (i = 0; i < 4; i++)
        buf[i] = 0;
    (void)getrandom(buf, 64, 0);
    return 0;
}
