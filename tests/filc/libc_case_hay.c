#include <string.h>

/* The haystack has no terminator. Returning here is the wrong outcome. */
int main(void)
{
    char h[4];

    h[0] = 'x';
    h[1] = 'A';
    h[2] = 'b';
    h[3] = 'C';
    strcasestr(h, "abc");
    return 0;
}
