#include <sys/random.h>

/* A null buffer is not an object. Returning here is the wrong outcome. */
int main(void)
{
    (void)getrandom(0, 1, 0);
    return 0;
}
