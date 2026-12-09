#include <unistd.h>
int main(void)
{
    char *envp[2];
    envp[0] = "PATH=/bin:/usr/bin";
    envp[1] = 0;
    execle("/bin/true", "true", (char *)0, envp);
    return 2;
}
