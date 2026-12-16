#include <sys/sysinfo.h>

/* A null record is not an object. Returning here is the wrong outcome. */
int main(void)
{
    (void)sysinfo(0);
    return 0;
}
