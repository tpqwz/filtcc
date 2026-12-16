#include <sys/wait.h>

/* One byte cannot hold a status word. Returning here is the wrong outcome. */
int main(void)
{
    char b[1];

    b[0] = 0;
    (void)waitpid(-1, (int *)b, WNOHANG);
    return 0;
}
