#include <unistd.h>

/* A null group list is not an object. Returning here is the wrong outcome. */
int main(void)
{
    (void)getgroups(1, 0);
    return 0;
}
