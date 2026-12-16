#include <signal.h>

/* Four bytes cannot hold a pending set. Returning here is the wrong outcome. */
int main(void)
{
    char buf[4];

    buf[0] = 0;
    buf[1] = 0;
    buf[2] = 0;
    buf[3] = 0;
    (void)sigpending((sigset_t *)buf);
    return 0;
}
