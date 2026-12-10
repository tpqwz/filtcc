/* Happy path for strcat, strncat, and strdup. */
extern void *malloc(unsigned long);
extern void free(void *);
extern long write(int, const void *, unsigned long);
extern char *strcat(char *, const char *);
extern char *strncat(char *, const char *, unsigned long);
extern char *strdup(const char *);

int main(void)
{
    char *d, *p, *q, *c, *s;
    static const char msg[] = "ok\n";

    d = malloc(8);
    d[0] = 'a';
    d[1] = 0;
    p = strcat(d, "bc");
    if (p[0] != 'a' || p[1] != 'b' || p[2] != 'c' || p[3] != 0)
        return 2;
    p = strcat(d, "");
    if (p[0] != 'a' || p[3] != 0)
        return 3;

    d[0] = 'a';
    d[1] = 0;
    p = strncat(d, "xyz", 2);
    if (p[0] != 'a' || p[1] != 'x' || p[2] != 'y' || p[3] != 0)
        return 4;
    d[0] = 'a';
    d[1] = 0;
    d[2] = 'Q';
    p = strncat(d, 0, 0);
    if (p[0] != 'a' || p[1] != 0)
        return 5;
    q = malloc(2);
    q[0] = 'z';
    q[1] = 0;
    d[0] = 'a';
    d[1] = 0;
    p = strncat(d, q, 8);
    if (p[0] != 'a' || p[1] != 'z' || p[2] != 0)
        return 6;

    s = malloc(3);
    s[0] = 'h';
    s[1] = 'i';
    s[2] = 0;
    c = strdup(s);
    free(s);
    if (!c || c[0] != 'h' || c[1] != 'i' || c[2] != 0)
        return 7;
    c[0] = 'H';
    if (c[0] != 'H')
        return 8;
    c = strdup("");
    if (!c || c[0] != 0)
        return 9;

    if (write(1, msg, 3) != 3)
        return 10;
    return 0;
}
