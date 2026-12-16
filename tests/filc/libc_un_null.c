#include <sys/utsname.h>

/* A null utsname has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    uname(0);
    return 0;
}
