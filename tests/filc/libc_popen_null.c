#include <stdio.h>

/* A null command has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    (void)popen(0, "r");
    return 0;
}
