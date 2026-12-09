#include <spawn.h>
#include <sys/wait.h>
int main(void)
{
    pid_t pid;
    char *argv[2];
    int st, n;
    int (*fn)(pid_t *, const char *, const posix_spawn_file_actions_t *,
        const posix_spawnattr_t *, char *const[], char *const[]);
    argv[0] = "true";
    argv[1] = 0;
    n = posix_spawn(&pid, "/bin/true", 0, 0, argv, 0);
    if (n != 0)
        return 2;
    if (waitpid(pid, &st, 0) < 0 || !WIFEXITED(st) || WEXITSTATUS(st) != 0)
        return 3;
    n = posix_spawnp(&pid, "true", 0, 0, argv, 0);
    if (n != 0)
        return 4;
    if (waitpid(pid, &st, 0) < 0 || !WIFEXITED(st) || WEXITSTATUS(st) != 0)
        return 5;
    fn = posix_spawn;
    n = fn(&pid, "/bin/true", 0, 0, argv, 0);
    if (n != 0)
        return 6;
    if (waitpid(pid, &st, 0) < 0 || !WIFEXITED(st) || WEXITSTATUS(st) != 0)
        return 7;
    n = posix_spawn(0, "/bin/true", 0, 0, argv, 0);
    if (n != 0)
        return 8;
    return 0;
}
