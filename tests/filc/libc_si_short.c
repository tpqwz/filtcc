#include <sys/sysinfo.h>

/* Four bytes cannot hold a 112-byte record. Returning here is the wrong outcome. */
int main(void)
{
    char b[4];
    int i;

    for (i = 0; i < 4; i++)
        b[i] = 0;
    (void)sysinfo((struct sysinfo *)b);
    return 0;
}
