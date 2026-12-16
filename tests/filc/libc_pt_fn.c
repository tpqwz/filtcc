#include <pthread.h>

/* A data address is not an init function. Returning here is the wrong outcome. */
int main(void)
{
    pthread_once_t once;
    char buf[8];
    int i;

    once = 0;
    for (i = 0; i < 8; i++)
        buf[i] = 0;
    buf[0] = 1;
    (void)pthread_once(&once, (void (*)(void))buf);
    return 0;
}
