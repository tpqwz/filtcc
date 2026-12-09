#include <unistd.h>
int main(void)
{
    char buf[64];
    int (*fn)(int, char *, size_t);
    int n;
    n = ttyname_r(0, buf, sizeof buf);
    if (n != 25)
        return 2;
    n = ttyname_r(0, buf, 0);
    if (n != 34)
        return 3;
    fn = ttyname_r;
    n = fn(0, buf, sizeof buf);
    if (n != 25)
        return 4;
    return 0;
}
