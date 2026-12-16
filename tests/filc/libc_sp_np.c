#include <spawn.h>

int main(void)
{
    pid_t pid;
    char *argv[2];

    argv[0] = "true";
    argv[1] = 0;
    (void)posix_spawn(&pid, 0, 0, 0, argv, 0);
    return 0;
}
