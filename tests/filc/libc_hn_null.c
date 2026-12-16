#include <unistd.h>

/* A null name has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    gethostname(0, 8);
    return 0;
}
