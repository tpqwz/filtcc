#include <strings.h>

/* A null string has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    strcasecmp(0, "a");
    return 0;
}
