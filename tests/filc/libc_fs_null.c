#include <unistd.h>

/* A null path has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    access(0, 0);
    return 0;
}
