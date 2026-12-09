#include <stdio.h>
int main(void)
{
    char m[1] = {'r'};
    (void)popen("/bin/echo hi", m);
    return 0;
}
