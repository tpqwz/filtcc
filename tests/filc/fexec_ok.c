#include <fcntl.h>
#include <unistd.h>
int fexecve(int fd, char *const argv[], char *const envp[]);
int main(void)
{
    char *argv[2];
    char *envp[1];
    int fd;
    argv[0] = "true";
    argv[1] = 0;
    envp[0] = 0;
    fd = open("/bin/true", O_RDONLY | O_CLOEXEC);
    if (fd < 0)
        return 2;
    /* This glibc rejects a null envp with EINVAL. An empty list inherits
     * nothing and still runs. */
    fexecve(fd, argv, envp);
    return 3;
}
