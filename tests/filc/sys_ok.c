#include <stdlib.h>
int main(void)
{
    int (*fn)(const char *);
    if (system("true") != 0)
        return 2;
    if (system(0) == 0)
        return 3;
    fn = system;
    if (fn("true") != 0)
        return 4;
    return 0;
}
