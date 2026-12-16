#include <poll.h>

/* A null list has no entries. Returning here is the wrong outcome. */
int main(void)
{
    (void)poll(0, 1, 0);
    return 0;
}
