/* Happy path for strtok. The saved pointer has to keep the object. */
extern void *malloc(unsigned long);
extern long write(int, const void *, unsigned long);
extern char *strtok(char *, const char *);

int main(void)
{
    char *s, *t, *u, *w;
    unsigned char *b;
    static const char msg[] = "ok\n";

    if (strtok(0, ","))
        return 2;

    s = malloc(6);
    s[0] = 'a';
    s[1] = ',';
    s[2] = 'b';
    s[3] = ',';
    s[4] = 'c';
    s[5] = 0;
    t = strtok(s, ",");
    if (!t || t[0] != 'a' || t[1] != 0)
        return 3;
    t = strtok(0, ",");
    if (!t || t[0] != 'b' || t[-1] != 0 || t[1] != 0)
        return 4;
    t = strtok(0, ",");
    if (!t || t[0] != 'c' || t[-1] != 0 || t[1] != 0)
        return 5;
    if (strtok(0, ","))
        return 6;

    u = malloc(5);
    u[0] = ',';
    u[1] = ',';
    u[2] = 'a';
    u[3] = ',';
    u[4] = 0;
    t = strtok(u, ",");
    if (!t || t[0] != 'a' || t[-1] != ',' || t[1] != 0)
        return 7;
    if (strtok(0, ","))
        return 8;

    w = malloc(3);
    w[0] = ',';
    w[1] = ',';
    w[2] = 0;
    if (strtok(w, ","))
        return 9;
    w[0] = 0;
    if (strtok(w, ","))
        return 10;

    w[0] = 'a';
    w[1] = 'b';
    w[2] = 0;
    t = strtok(w, "");
    if (!t || t[0] != 'a' || t[1] != 'b' || t[2] != 0)
        return 11;
    if (strtok(0, ""))
        return 12;

    s = malloc(6);
    s[0] = 'a';
    s[1] = ';';
    s[2] = 'b';
    s[3] = ',';
    s[4] = 'c';
    s[5] = 0;
    t = strtok(s, ";,");
    if (!t || t[0] != 'a' || t[1] != 0)
        return 13;
    /* A new string replaces the saved one. */
    w = malloc(4);
    w[0] = 'x';
    w[1] = '-';
    w[2] = 'y';
    w[3] = 0;
    t = strtok(w, "-");
    if (!t || t[0] != 'x' || t[1] != 0)
        return 14;
    t = strtok(0, "-");
    if (!t || t[0] != 'y' || t[-1] != 0)
        return 15;

    b = malloc(4);
    b[0] = 'a';
    b[1] = 0x80;
    b[2] = 'b';
    b[3] = 0;
    t = strtok((char *)b, "\x80");
    if (!t || t[0] != 'a' || t[1] != 0)
        return 16;
    t = strtok(0, "\x80");
    if (!t || t[0] != 'b' || (unsigned char)t[-1] != 0)
        return 17;

    if (write(1, msg, 3) != 3)
        return 18;
    return 0;
}
