#include <strings.h>

/* Four bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    char a[4];

    a[0] = 'A';
    a[1] = 'b';
    a[2] = 'C';
    a[3] = 'd';
    strcasecmp(a, "abcd");
    return 0;
}
