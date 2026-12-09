#include <unistd.h>
int main(void)
{
    int (*fn)(const char *, const char *, ...);
    fn = execl;
    fn("/bin/true", "true", (char *)0);
    return 2;
}
