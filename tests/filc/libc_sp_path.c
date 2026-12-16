#include <spawn.h>

int main(void)
{
    char p[4];
    pid_t pid;
    char *argv[2];

    p[0] = '/';
    p[1] = 'b';
    p[2] = 'i';
    p[3] = 'n';
    argv[0] = "true";
    argv[1] = 0;
    (void)posix_spawn(&pid, p, 0, 0, argv, 0);
    return 0;
}
