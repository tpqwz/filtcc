#include <unistd.h>

/* A null path has no bytes. Returning here is the wrong outcome. */
int main(void)
{
    char *av[2];

    av[0] = (char *)"x";
    av[1] = 0;
    execve(0, av, 0);
    return 0;
}
