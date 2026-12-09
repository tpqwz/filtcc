#include <unistd.h>
int main(void)
{
    char p[4] = {'/', 'b', 'i', 'n'};
    execl(p, "true", (char *)0);
    return 0;
}
