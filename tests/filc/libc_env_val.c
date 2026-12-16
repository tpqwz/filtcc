#include <stdlib.h>

/* A null value has no characters. Returning here is the wrong outcome. */
int main(void)
{
    (void)setenv("A", 0, 1);
    return 0;
}
