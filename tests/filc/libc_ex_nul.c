#include <unistd.h>

/* Four path bytes and no terminator. Returning here is the wrong outcome. */
int main(void)
{
    char path[4];
    char *av[2];

    path[0] = '/';
    path[1] = 'b';
    path[2] = 'i';
    path[3] = 'n';
    av[0] = (char *)"x";
    av[1] = 0;
    execve(path, av, 0);
    return 0;
}
