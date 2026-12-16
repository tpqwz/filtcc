#include <strings.h>

/* The second string has no terminator. Returning here is the wrong outcome. */
int main(void)
{
    char b[4];

    b[0] = 'A';
    b[1] = 'b';
    b[2] = 'C';
    b[3] = 'd';
    strcasecmp("abcd", b);
    return 0;
}
