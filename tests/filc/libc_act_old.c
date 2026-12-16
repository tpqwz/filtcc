#include <signal.h>

/* Four bytes cannot hold the saved action. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];

    buf[0] = 0;
    buf[1] = 0;
    buf[2] = 0;
    buf[3] = 0;
    (void)sigaction(10, 0, (struct sigaction *)buf);
    return 0;
}
