#include <errno.h>
#include <spawn.h>
#include <sys/wait.h>
#include <unistd.h>

static int reap(pid_t pid)
{
    int st;

    st = 0;
    if (waitpid(pid, &st, 0) < 0)
        return 0;
    if (!WIFEXITED(st) || WEXITSTATUS(st) != 0)
        return 0;
    return 1;
}

/* A null environment is inherited. The return is an errno value. */
int main(void)
{
    pid_t pid;
    char *argv[2];
    char *env[2];
    char empty[1];
    int n;
    int st;
    int (*fn)(pid_t *, const char *, const posix_spawn_file_actions_t *,
        const posix_spawnattr_t *, char *const[], char *const[]);

    argv[0] = "true";
    argv[1] = 0;
    pid = 0;
    errno = 7;
    n = posix_spawn(&pid, "/bin/true", 0, 0, argv, 0);
    if (n != 0 || pid <= 0 || errno != 7 || !reap(pid))
        return 1;

    pid = 0;
    errno = 7;
    n = posix_spawnp(&pid, "true", 0, 0, argv, 0);
    if (n != 0 || pid <= 0 || errno != 7 || !reap(pid))
        return 2;

    env[0] = "PATH=/bin";
    env[1] = 0;
    pid = 0;
    errno = 7;
    n = posix_spawnp(&pid, "true", 0, 0, argv, env);
    if (n != 0 || pid <= 0 || errno != 7 || !reap(pid))
        return 3;

    env[0] = "PATH=/no/such/filtcc-dir";
    env[1] = 0;
    pid = 99;
    errno = 7;
    n = posix_spawnp(&pid, "true", 0, 0, argv, env);
    if (n != 2 || pid != 99 || errno != 2)
        return 4;

    fn = posix_spawn;
    pid = 0;
    errno = 7;
    n = fn(&pid, "/bin/true", 0, 0, argv, 0);
    if (n != 0 || pid <= 0 || errno != 7 || !reap(pid))
        return 5;

    errno = 7;
    n = posix_spawn(0, "/bin/true", 0, 0, argv, 0);
    if (n != 0 || errno != 7)
        return 6;
    st = 0;
    if (waitpid(-1, &st, 0) < 0 || !WIFEXITED(st) || WEXITSTATUS(st) != 0)
        return 7;

    pid = 99;
    errno = 7;
    n = posix_spawn(&pid, "/no/such/filtcc-bin", 0, 0, argv, 0);
    if (n != 2 || pid != 99 || errno != 2)
        return 8;

    pid = 99;
    errno = 7;
    n = posix_spawnp(&pid, "filtcc-no-such-cmd", 0, 0, argv, 0);
    if (n != 2 || pid != 99 || errno != 2)
        return 9;

    empty[0] = 0;
    pid = 99;
    errno = 7;
    n = posix_spawn(&pid, empty, 0, 0, argv, 0);
    if (n != 2 || pid != 99 || errno != 2)
        return 10;

    pid = 99;
    errno = 7;
    n = posix_spawn(&pid, "/tmp", 0, 0, argv, 0);
    if (n != 13 || pid != 99 || errno != 13)
        return 11;

    if (write(1, "ok\n", 3) != 3)
        return 12;
    return 0;
}
