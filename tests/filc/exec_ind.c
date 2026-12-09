#include <unistd.h>
int main(void)
{
    char *argv[2];
    int (*fn)(const char *, char *const[]);
    argv[0] = "true";
    argv[1] = 0;
    fn = execvp;
    fn("true", argv);
    return 2;
}
