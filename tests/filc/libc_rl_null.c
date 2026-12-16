#include <sys/resource.h>

/* A null limit is not an object. Returning here is the wrong outcome. */
int main(void)
{
    (void)getrlimit(RLIMIT_NOFILE, 0);
    return 0;
}
