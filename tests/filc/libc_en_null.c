#include <unistd.h>

/* A null buffer is not an object. Returning here is the wrong outcome. */
int main(void)
{
    (void)getentropy(0, 1);
    return 0;
}
