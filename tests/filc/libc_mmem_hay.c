#include <string.h>

/* The haystack is shorter than the length. Returning here is the wrong outcome. */
int main(void)
{
    char h[4];

    h[0] = 'a';
    h[1] = 'b';
    h[2] = 'c';
    h[3] = 'd';
    memmem(h, 5, "a", 1);
    return 0;
}
