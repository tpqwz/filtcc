#include <spawn.h>

int main(void)
{
    pid_t pid;
    char b[4];
    char *argv[2];

    argv[0] = "true";
    argv[1] = 0;
    (void)posix_spawn(&pid, "/bin/true",
        (posix_spawn_file_actions_t *)b, 0, argv, 0);
    return 0;
}
