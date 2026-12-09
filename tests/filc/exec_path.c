#include <unistd.h>
int main(void)
{
    char p[4] = {'/', 'b', 'i', 'n'};
    char *argv[2];
    argv[0] = "true";
    argv[1] = 0;
    (void)execv(p, argv);
    return 0;
}
