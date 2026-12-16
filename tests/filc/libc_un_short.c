#include <sys/utsname.h>

/* Four bytes are not a utsname. Returning here is the wrong outcome. */
int main(void)
{
    char b[4];

    b[0] = 'a';
    b[1] = 'b';
    b[2] = 'c';
    b[3] = 'd';
    uname((struct utsname *)b);
    return 0;
}
