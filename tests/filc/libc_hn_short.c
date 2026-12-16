#include <unistd.h>

/* Two bytes cannot hold a 64-byte name. Returning here is the wrong outcome. */
int main(void)
{
    char b[2];

    b[0] = 'Q';
    b[1] = 'Q';
    gethostname(b, 64);
    return 0;
}
