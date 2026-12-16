#include <sched.h>

/* A null parameter is not an object. Returning here is the wrong outcome. */
int main(void)
{
    (void)sched_setparam(0, 0);
    return 0;
}
