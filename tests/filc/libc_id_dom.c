#include <unistd.h>

/* Four bytes cannot hold an 80-byte name. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];
    int i;

    for (i = 0; i < 4; i++)
        buf[i] = 0;
    (void)getdomainname(buf, 80);
    return 0;
}
