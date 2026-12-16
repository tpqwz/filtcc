#include <string.h>

/* The needle is shorter than the length. Returning here is the wrong outcome. */
int main(void)
{
    char h[4];
    char n[4];

    h[0] = 'a';
    h[1] = 'b';
    h[2] = 'c';
    h[3] = 'd';
    n[0] = 'a';
    n[1] = 'b';
    n[2] = 'c';
    n[3] = 'd';
    memmem(h, 4, n, 5);
    return 0;
}
