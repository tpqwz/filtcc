#include <errno.h>
#include <string.h>
#include <unistd.h>

extern void *malloc(unsigned long);
extern void free(void *);

int main(void)
{
    char buf[8];
    char slot;
    char a[8];
    char b[8];
    char high[] = "\x80";
    char *p;
    unsigned i;

    errno = 7;
    if (strxfrm(0, "ab", 0) != 2)
        return 2;
    for (i = 0; i < 8; i++)
        buf[i] = 0x5a;
    if (strxfrm(buf, "ab", 8) != 2 || buf[0] != 'a' || buf[1] != 'b'
        || buf[2] != 0 || buf[3] != 0x5a)
        return 3;
    slot = 99;
    if (strxfrm(&slot, "ab", 0) != 2 || slot != 99)
        return 4;
    if (strxfrm(a, "a", 8) != 1 || strxfrm(b, "b", 8) != 1
        || strcmp(a, b) >= 0)
        return 5;
    for (i = 0; i < 8; i++)
        buf[i] = 0x5a;
    if (strxfrm(buf, "hello", 4) != 5 || buf[0] != 'h' || buf[1] != 'e'
        || buf[2] != 'l' || buf[3] != 'l' || buf[4] != 0x5a)
        return 6;
    for (i = 0; i < 8; i++)
        buf[i] = 0x5a;
    if (strxfrm(buf, "hello", 1) != 5 || buf[0] != 'h' || buf[1] != 0x5a)
        return 7;
    for (i = 0; i < 8; i++)
        buf[i] = 0x5a;
    if (strxfrm(buf, "", 4) != 0 || buf[0] != 0 || buf[1] != 0x5a)
        return 8;
    if (strxfrm(buf, high, 4) != 1 || (unsigned char)buf[0] != 0x80
        || buf[1] != 0)
        return 9;
    p = malloc(4);
    if (!p)
        return 10;
    if (strxfrm(p, "ab", 100) != 2 || p[0] != 'a' || p[1] != 'b'
        || p[2] != 0)
        return 11;
    free(p);
    if (errno != 7)
        return 12;
    if (write(1, "ok\n", 3) != 3)
        return 13;
    return 0;
}
