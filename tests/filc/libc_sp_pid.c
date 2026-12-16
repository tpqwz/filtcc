#include <spawn.h>

int main(void)
{
    char b[1];
    char *argv[2];

    argv[0] = "true";
    argv[1] = 0;
    (void)posix_spawn((pid_t *)b, "/bin/true", 0, 0, argv, 0);
    return 0;
}
