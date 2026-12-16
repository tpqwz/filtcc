#include <stdio.h>

/* A null mode has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    (void)popen("/bin/true", 0);
    return 0;
}
