#include <string.h>

/* A null haystack has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    memmem(0, 4, "ab", 2);
    return 0;
}
