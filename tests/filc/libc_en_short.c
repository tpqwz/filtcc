#include <unistd.h>

/* Four bytes cannot hold 32 entropy bytes. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];
    int i;

    for (i = 0; i < 4; i++)
        buf[i] = 0;
    (void)getentropy(buf, 32);
    return 0;
}
