#include <pthread.h>

static void fn(void)
{
}

/* A null once control is not an object. Returning here is the wrong outcome. */
int main(void)
{
    (void)pthread_once(0, fn);
    return 0;
}
