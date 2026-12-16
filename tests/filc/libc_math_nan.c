#include <math.h>

int main(void)
{
    char tag[4];

    tag[0] = 'a';
    tag[1] = 'b';
    tag[2] = 'c';
    tag[3] = 'd';
    (void)nan(tag);
    return 0;
}
