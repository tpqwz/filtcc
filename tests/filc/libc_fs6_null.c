#include <unistd.h>

/* A null path has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    truncate(0, 1);
    return 0;
}
