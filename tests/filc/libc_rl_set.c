#include <sys/resource.h>

/* Four bytes cannot hold a limit. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];
    int i;

    for (i = 0; i < 4; i++)
        buf[i] = 0;
    (void)setrlimit(RLIMIT_NOFILE, (struct rlimit *)buf);
    return 0;
}
