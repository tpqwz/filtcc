#include <unistd.h>
int main(void)
{
    char *argv[2];
    argv[0] = "nope";
    argv[1] = 0;
    if (execv("/no/such/filc_exec", argv) != -1)
        return 2;
    return 0;
}
