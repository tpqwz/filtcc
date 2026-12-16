#include <unistd.h>

/* A null name with a positive length is not an object. */
int main(void)
{
    (void)getlogin_r(0, 8);
    return 0;
}
