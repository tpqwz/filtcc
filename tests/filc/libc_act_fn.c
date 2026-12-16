#include <signal.h>

/* A data address is not a handler. Returning here is the wrong outcome. */
int main(void)
{
    struct sigaction sa;
    char buf[8];
    unsigned char *b;
    int i;

    b = (unsigned char *)&sa;
    for (i = 0; i < (int)sizeof sa; i++)
        b[i] = 0;
    buf[0] = 1;
    sa.sa_handler = (void (*)(int))buf;
    (void)sigaction(10, &sa, 0);
    return 0;
}
