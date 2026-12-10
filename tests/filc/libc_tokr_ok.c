/* Two strtok_r saves stay independent of each other and of strtok. */
extern void *malloc(unsigned long);
extern long write(int, const void *, unsigned long);
extern char *strtok(char *, const char *);
extern char *strtok_r(char *, const char *, char **);

int main(void)
{
    char *save = 0;
    char *save2 = 0;
    char *s, *u, *q, *t;
    static const char msg[] = "ok\n";

    if (strtok_r(0, ",", &save))
        return 2;

    s = malloc(6);
    s[0] = 'a';
    s[1] = ',';
    s[2] = 'b';
    s[3] = ',';
    s[4] = 'c';
    s[5] = 0;
    t = strtok_r(s, ",", &save);
    if (!t || t[0] != 'a' || t[1] != 0)
        return 3;

    q = malloc(4);
    q[0] = 'p';
    q[1] = ';';
    q[2] = 'q';
    q[3] = 0;
    t = strtok(q, ";");
    if (!t || t[0] != 'p' || t[1] != 0)
        return 4;

    t = strtok_r(0, ",", &save);
    if (!t || t[0] != 'b' || t[-1] != 0 || t[1] != 0)
        return 5;

    u = malloc(4);
    u[0] = 'x';
    u[1] = '-';
    u[2] = 'y';
    u[3] = 0;
    t = strtok_r(u, "-", &save2);
    if (!t || t[0] != 'x' || t[1] != 0)
        return 6;
    t = strtok_r(0, ",", &save);
    if (!t || t[0] != 'c' || t[-1] != 0 || t[1] != 0)
        return 7;
    t = strtok_r(0, "-", &save2);
    if (!t || t[0] != 'y' || t[-1] != 0)
        return 8;
    if (strtok_r(0, ",", &save) || strtok_r(0, "-", &save2))
        return 9;
    t = strtok(0, ";");
    if (!t || t[0] != 'q' || t[-1] != 0)
        return 10;

    if (write(1, msg, 3) != 3)
        return 11;
    return 0;
}
