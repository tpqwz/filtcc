#include <unistd.h>

/* A null buffer with a positive length is not an object. */
int main(void)
{
    (void)confstr(_CS_PATH, 0, 8);
    return 0;
}
