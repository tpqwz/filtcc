#include <string.h>

/* A null buffer with a positive length is not an object. */
int main(void)
{
    (void)strerror_r(0, 0, 8);
    return 0;
}
