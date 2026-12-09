#include <unistd.h>
int main(void)
{
    char *argv[2];
    char *envp[2];
    argv[0] = "true";
    argv[1] = 0;
    envp[0] = "PATH=/bin:/usr/bin";
    envp[1] = 0;
    execve("/bin/true", argv, envp);
    return 2;
}
