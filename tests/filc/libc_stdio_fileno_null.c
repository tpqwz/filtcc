#include <stdio.h>

/* A null stream has no descriptor. Returning here is the wrong outcome. */
int main(void)
{
    int fd;

    fd = fileno(0);
    if (fd < 0)
        return 2;
    return 0;
}
