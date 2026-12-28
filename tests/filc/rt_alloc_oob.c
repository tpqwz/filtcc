#include <stdlib.h>

#define N 10000
static char *blocks[N];

/* Bounds still hold after the object table has grown. */
int main(void)
{
    int i;
    for (i = 0; i < N; i++) {
        blocks[i] = malloc(24);
        if (!blocks[i])
            return 2;
        blocks[i][23] = 1;
    }
    blocks[N / 2][24] = 1;
    return 0;
}
