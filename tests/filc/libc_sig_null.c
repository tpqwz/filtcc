#include <signal.h>

/* A null set has no bits. Returning here is the wrong outcome. */
int main(void)
{
    (void)sigemptyset(0);
    return 0;
}
