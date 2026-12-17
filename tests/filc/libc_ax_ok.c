#include <errno.h>

/* Integer auxv values come from startup. A pointer entry is ENOENT. */

unsigned long getauxval(unsigned long);
int getpagesize(void);
int getuid(void);
int geteuid(void);
int getgid(void);
int getegid(void);
long sysconf(int);
long write(int, const void *, unsigned long);

static int is0(unsigned long type)
{
    unsigned long v;

    errno = 7;
    v = getauxval(type);
    return v == 0 && errno == 2;
}

int main(void)
{
    unsigned long v;

    errno = 7;
    if (getauxval(6) != (unsigned long)getpagesize() || errno != 7)
        return 1;
    errno = 7;
    if (getauxval(11) != (unsigned long)getuid() || errno != 7)
        return 2;
    errno = 7;
    if (getauxval(12) != (unsigned long)geteuid() || errno != 7)
        return 3;
    errno = 7;
    if (getauxval(13) != (unsigned long)getgid() || errno != 7)
        return 4;
    errno = 7;
    if (getauxval(14) != (unsigned long)getegid() || errno != 7)
        return 5;
    errno = 7;
    if (getauxval(17) != 100 || getauxval(17) != (unsigned long)sysconf(2)
            || errno != 7)
        return 6;
    errno = 7;
    if (getauxval(23) != 0 || errno != 7)
        return 7;
    errno = 7;
    if (getauxval(8) != 0 || errno != 7)
        return 8;
    errno = 7;
    v = getauxval(4);
    if (v != 56 || errno != 7)
        return 9;
    errno = 7;
    v = getauxval(5);
    if (v == 0 || errno != 7)
        return 10;
    errno = 7;
    v = getauxval(16);
    if (v == 0 || errno != 7)
        return 11;
    errno = 7;
    v = getauxval(26);
    if (v == 0 || errno != 7)
        return 12;
    errno = 7;
    v = getauxval(51);
    if (v == 0 || errno != 7)
        return 13;
    errno = 7;
    v = getauxval(27);
    if (v == 0 || errno != 7)
        return 14;
    errno = 7;
    v = getauxval(28);
    if (v == 0 || errno != 7)
        return 15;

    if (!is0(3) || !is0(7) || !is0(9) || !is0(15) || !is0(25) || !is0(31)
            || !is0(33))
        return 16;
    if (!is0(10) || !is0(999))
        return 17;

    if (write(1, "ok\n", 3) != 3)
        return 18;
    return 0;
}
