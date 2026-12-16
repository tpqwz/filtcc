#include <unistd.h>

/* A null name is not an object. Returning here is the wrong outcome. */
int main(void)
{
    (void)getdomainname(0, 1);
    return 0;
}
