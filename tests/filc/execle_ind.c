#include <unistd.h>
int main(void)
{
    char *envp[2];
    int (*fn)(const char *, const char *, ...);
    envp[0] = "PATH=/bin:/usr/bin";
    envp[1] = 0;
    fn = execle;
    fn("/bin/true", "true", (char *)0, envp);
    return 2;
}
