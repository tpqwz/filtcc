#include <unistd.h>
int main(void)
{
    char e[4] = {'A', '=', 'b', 'c'};
    char *argv[2];
    char *envp[2];
    argv[0] = "true";
    argv[1] = 0;
    envp[0] = e;
    envp[1] = 0;
    (void)execve("/bin/true", argv, envp);
    return 0;
}
