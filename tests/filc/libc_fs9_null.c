#include <stdlib.h>

/* A null template has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    mkstemp(0);
    return 0;
}
