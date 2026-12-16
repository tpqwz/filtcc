#include <unistd.h>

/* Four bytes cannot hold a 64-byte tty name. Returning here is the wrong outcome. */
int main(void)
{
    char b[4];
    int i;

    for (i = 0; i < 4; i++)
        b[i] = 0;
    (void)ttyname_r(0, b, 64);
    return 0;
}
