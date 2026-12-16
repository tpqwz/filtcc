#include <stdlib.h>

/* A null name has no characters. Returning here is the wrong outcome. */
int main(void)
{
    (void)unsetenv(0);
    return 0;
}
