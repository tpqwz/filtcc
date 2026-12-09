#include <unistd.h>
int main(void)
{
    char b[4];
    (void)getlogin_r(b, 64);
    return 0;
}
