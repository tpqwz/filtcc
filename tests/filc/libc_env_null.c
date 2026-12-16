#include <stdlib.h>

/* A null name has no characters. Returning here is the wrong outcome. */
int main(void)
{
    (void)setenv(0, "a", 1);
    return 0;
}
