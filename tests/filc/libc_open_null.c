#include <fcntl.h>

int main(void)
{
    (void)open(0, O_RDONLY, 0);
    return 0;
}
