#include <errno.h>
#include <string.h>

int main(void)
{
    strerror(ENOENT)[0] = 'x';
    return 0;
}
