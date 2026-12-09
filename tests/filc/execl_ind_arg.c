#include <unistd.h>
int main(void)
{
    char s[2] = {'a', 'b'};
    int (*fn)(const char *, const char *, ...);
    fn = execl;
    fn("/bin/true", s, (char *)0);
    return 0;
}
