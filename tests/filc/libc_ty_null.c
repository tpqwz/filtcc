#include <unistd.h>

/* A null name with a positive length is not an object. */
int main(void)
{
    (void)ttyname_r(0, 0, 8);
    return 0;
}
