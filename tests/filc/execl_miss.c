#include <unistd.h>
int main(void)
{
    if (execl("/no/such/filc_execl", "nope", (char *)0) != -1)
        return 2;
    return 0;
}
