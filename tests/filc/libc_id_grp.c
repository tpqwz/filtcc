#include <unistd.h>

/* Four bytes cannot hold two group ids. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];
    int i;

    for (i = 0; i < 4; i++)
        buf[i] = 0;
    (void)getgroups(2, (gid_t *)buf);
    return 0;
}
