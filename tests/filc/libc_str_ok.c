/* Happy path for the freestanding string functions. */
extern void *malloc(unsigned long);
extern long write(int, const void *, unsigned long);
extern int strcmp(const char *, const char *);
extern int strncmp(const char *, const char *, unsigned long);
extern char *strcpy(char *, const char *);
extern char *strncpy(char *, const char *, unsigned long);
extern char *strchr(const char *, int);
extern char *strrchr(const char *, int);

int main(void)
{
    char *d, *p, *q;
    unsigned char *hi;
    static const char msg[] = "ok\n";

    if (strcmp("hi", "hi") != 0 || strcmp("", "") != 0)
        return 2;
    if (strcmp("abc", "abd") >= 0 || strcmp("a", "") <= 0)
        return 3;
    hi = malloc(2);
    hi[0] = 0x80;
    hi[1] = 0;
    if (strcmp((char *)hi, "\x01") <= 0)
        return 4;
    if (strcmp("\x01", (char *)hi) >= 0)
        return 5;

    if (strncmp("abc", "abd", 2) != 0 || strncmp("abc", "abd", 3) >= 0)
        return 6;
    if (strncmp(0, 0, 0) != 0 || strncmp(0, "hi", 0) != 0)
        return 7;

    d = malloc(8);
    p = strcpy(d, "ab");
    if (p[0] != 'a' || p[1] != 'b' || p[2] != 0)
        return 8;

    d[7] = 'Q';
    p = strncpy(d, "xy", 8);
    if (p[0] != 'x' || p[1] != 'y' || p[2] != 0 || p[7] != 0)
        return 9;
    q = malloc(2);
    q[0] = 'z';
    q[1] = 0;
    d[7] = 'Q';
    p = strncpy(d, q, 8);
    if (p[0] != 'z' || p[1] != 0 || p[7] != 0)
        return 10;
    d[0] = 'Q';
    if (strncpy(d, "no", 0)[0] != 'Q')
        return 11;
    d[4] = 'Z';
    p = strncpy(d, "hello", 4);
    if (p[0] != 'h' || p[3] != 'l' || d[4] != 'Z')
        return 12;

    q = malloc(5);
    q[0] = 'a';
    q[1] = 'b';
    q[2] = 'c';
    q[3] = 'b';
    q[4] = 0;
    p = strchr(q, 'b');
    if (!p || p[0] != 'b' || p[1] != 'c' || p[-1] != 'a')
        return 13;
    if (strchr(q, 'z'))
        return 14;
    p = strchr(q, 0);
    if (!p || p[0] != 0 || p[-1] != 'b')
        return 15;
    p = strrchr(q, 'b');
    if (!p || p[0] != 'b' || p[1] != 0 || p[-1] != 'c')
        return 16;
    p = strrchr(q, 0);
    if (!p || p[0] != 0 || p[-1] != 'b')
        return 17;

    if (write(1, msg, 3) != 3)
        return 18;
    return 0;
}
