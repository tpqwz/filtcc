#include <stdlib.h>

/* A literal template cannot be rewritten. Returning here is the wrong outcome. */
int main(void)
{
    mkstemp("fXXXXXX");
    return 0;
}
