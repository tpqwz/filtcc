#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

char *secure_getenv(const char *name);

/* Set, keep, replace, and remove variables. The shell string is not copied. */
int main(void)
{
    char buf[] = "FILC_PUTENV=hi";
    char *e;
    char *(*ge)(const char *);
    char *(*sg)(const char *);
    int (*se)(const char *, const char *, int);
    int (*pe)(char *);
    int (*ue)(const char *);

    se = setenv;
    ge = getenv;
    sg = secure_getenv;
    pe = putenv;
    ue = unsetenv;
    errno = 7;
    if (se("FILC_EV", "ab", 1) != 0 || errno != 7)
        return 2;
    e = ge("FILC_EV");
    if (!e || e[0] != 'a' || e[1] != 'b' || e[2] != 0)
        return 3;
    e[0] = 'q';
    if (e[0] != 'q')
        return 4;
    errno = 7;
    if (se("FILC_EV", "zz", 0) != 0 || errno != 7)
        return 5;
    e = sg("FILC_EV");
    if (!e || e[0] != 'q' || e[1] != 'b' || e[2] != 0 || errno != 7)
        return 6;
    errno = 7;
    if (se("FILC_KEEP", "one", 1) != 0 || errno != 7)
        return 7;
    errno = 7;
    if (se("FILC_EV", "cd", 1) != 0 || errno != 7)
        return 8;
    e = ge("FILC_EV");
    if (!e || e[0] != 'c' || e[1] != 'd' || e[2] != 0)
        return 9;
    e = ge("FILC_KEEP");
    if (!e || e[0] != 'o' || e[1] != 'n' || e[2] != 'e' || e[3] != 0)
        return 10;
    if (ge("FILC_NO_SUCH_VAR_ZZZ") != 0)
        return 11;
    errno = 7;
    if (pe(buf) != 0 || errno != 7)
        return 12;
    e = ge("FILC_PUTENV");
    if (!e || e[0] != 'h' || e[1] != 'i' || e[2] != 0)
        return 13;
    e[0] = 'H';
    if (buf[12] != 'H')
        return 14;
    errno = 7;
    if (ue("FILC_EV") != 0 || errno != 7)
        return 15;
    if (ge("FILC_EV") != 0)
        return 16;
    e = ge("FILC_KEEP");
    if (!e || e[0] != 'o')
        return 17;
    errno = 7;
    if (ue("FILC_PUTENV") != 0 || errno != 7)
        return 18;
    if (ge("FILC_PUTENV") != 0)
        return 19;
    errno = 7;
    if (se("FILC_BARE", "z", 1) != 0 || errno != 7)
        return 20;
    errno = 7;
    if (pe("FILC_BARE") != 0 || errno != 7)
        return 21;
    if (ge("FILC_BARE") != 0)
        return 22;
    errno = 7;
    if (se("", "a", 1) != -1 || errno != 22)
        return 23;
    errno = 7;
    if (se("A=B", "a", 1) != -1 || errno != 22)
        return 24;
    errno = 7;
    if (ue("") != -1 || errno != 22)
        return 25;
    errno = 7;
    if (ue("A=B") != -1 || errno != 22)
        return 26;
    errno = 7;
    if (ue("FILC_NO_SUCH_VAR_ZZZ") != 0 || errno != 7)
        return 27;
    if (write(1, "ok\n", 3) != 3)
        return 28;
    return 0;
}
