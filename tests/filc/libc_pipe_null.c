#include <unistd.h>

/* A null pair has no room for two descriptors. Returning here is the wrong outcome. */
int main(void)
{
    (void)pipe(0);
    return 0;
}
