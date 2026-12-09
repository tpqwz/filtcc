#include <unistd.h>
int execvpe(const char *file, char *const argv[], char *const envp[]);
int main(void)
{
    char *argv[2];
    char *envp[2];
    argv[0] = "true";
    argv[1] = 0;
    envp[0] = "PATH=/bin:/usr/bin";
    envp[1] = 0;
    execvpe("true", argv, envp);
    return 2;
}
