#include <stdio.h>

/* Four bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    char cmd[4];

    cmd[0] = 'e';
    cmd[1] = 'c';
    cmd[2] = 'h';
    cmd[3] = 'o';
    (void)popen(cmd, "r");
    return 0;
}
