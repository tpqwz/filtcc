#include <spawn.h>
int main(void)
{
    char p[4] = {'/', 'b', 'i', 'n'};
    pid_t pid;
    char *argv[2];
    argv[0] = "true";
    argv[1] = 0;
    (void)posix_spawn(&pid, p, 0, 0, argv, 0);
    return 0;
}
