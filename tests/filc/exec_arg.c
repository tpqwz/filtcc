#include <unistd.h>
int main(void)
{
    char s[4] = {'t', 'r', 'u', 'e'};
    char *argv[2];
    argv[0] = s;
    argv[1] = 0;
    (void)execv("/bin/true", argv);
    return 0;
}
