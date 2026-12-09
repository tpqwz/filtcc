#include <unistd.h>
int main(void)
{
    char e[3] = {'A', '=', 'x'};
    char *envp[2];
    envp[0] = e;
    envp[1] = 0;
    execle("/bin/true", "true", (char *)0, envp);
    return 0;
}
