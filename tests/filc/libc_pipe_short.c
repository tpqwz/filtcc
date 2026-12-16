#include <unistd.h>

/* Four bytes cannot hold two descriptors. Returning here is the wrong outcome. */
int main(void)
{
    char slot[4];

    slot[0] = 1;
    slot[1] = 2;
    slot[2] = 3;
    slot[3] = 4;
    (void)pipe((int *)slot);
    return 0;
}
