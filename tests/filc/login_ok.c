#include <unistd.h>
int main(void)
{
    char buf[64];
    int (*fn)(char *, size_t);
    int n;
    n = getlogin_r(buf, sizeof buf);
    if (n != 25)
        return 2;
    n = getlogin_r(buf, 0);
    if (n != 25)
        return 3;
    fn = getlogin_r;
    n = fn(buf, sizeof buf);
    if (n != 25)
        return 4;
    return 0;
}
