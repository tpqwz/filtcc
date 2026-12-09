#include <fcntl.h>
#include <unistd.h>
int execveat(int dirfd, const char *path, char *const argv[],
    char *const envp[], int flags);
int main(void)
{
    char *argv[2];
    argv[0] = "true";
    argv[1] = 0;
    execveat(AT_FDCWD, "/bin/true", argv, 0, 0);
    return 2;
}
