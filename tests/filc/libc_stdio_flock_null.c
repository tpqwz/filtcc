#include <stdio.h>

/* A null stream has no lock. Returning here is the wrong outcome. */
int main(void)
{
    flockfile(0);
    return 0;
}
