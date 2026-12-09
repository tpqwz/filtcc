#include <unistd.h>
int main(void)
{
    char *argv[1];
    argv[0] = "true";
    (void)execv("/bin/true", argv);
    return 0;
}
