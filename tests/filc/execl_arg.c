#include <unistd.h>
int main(void)
{
    char s[4] = {'t', 'r', 'u', 'e'};
    execl("/bin/true", s, (char *)0);
    return 0;
}
