#include <stdio.h>
int main(void)
{
    char c[4] = {'e', 'c', 'h', 'o'};
    (void)popen(c, "r");
    return 0;
}
