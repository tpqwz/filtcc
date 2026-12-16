#include <spawn.h>

int main(void)
{
    pid_t pid;
    char *argv[1];

    argv[0] = "true";
    (void)posix_spawn(&pid, "/bin/true", 0, 0, argv, 0);
    return 0;
}
