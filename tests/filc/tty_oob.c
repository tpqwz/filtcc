#include <unistd.h>
int main(void)
{
    char b[4];
    (void)ttyname_r(0, b, 64);
    return 0;
}
