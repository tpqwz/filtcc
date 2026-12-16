unsigned long strnlen(const char *, unsigned long);
char *strndup(const char *, unsigned long);
char *stpcpy(char *, const char *);
char *stpncpy(char *, const char *, unsigned long);
void *memccpy(void *, const void *, int, unsigned long);
void free(void *);
long write(int, const void *, unsigned long);

/* Bounded string copies. A count of zero does not read. */
int main(void)
{
    unsigned long (*sl)(const char *, unsigned long);
    char d[8];
    char e[4];
    char f[8];
    char g[8];
    char *p;
    char *s;
    void *q;
    int i;

    sl = strnlen;
    if (sl("abc", 10) != 3 || strnlen("abc", 2) != 2 || strnlen(0, 0) != 0)
        return 1;
    s = strndup(0, 0);
    if (!s || s[0] != 0)
        return 2;
    free(s);
    s = strndup("hello", 3);
    if (!s || s[0] != 'h' || s[1] != 'e' || s[2] != 'l' || s[3] != 0)
        return 3;
    free(s);
    s = strndup("hello", 0);
    if (!s || s[0] != 0)
        return 4;
    free(s);

    p = stpcpy(f, "hi");
    if (p != f + 2 || *p != 0 || f[0] != 'h' || f[1] != 'i')
        return 5;
    for (i = 0; i < 8; i++)
        d[i] = 1;
    p = stpncpy(d, "ab", 5);
    if (p != d + 2 || d[0] != 'a' || d[1] != 'b')
        return 6;
    if (d[2] != 0 || d[3] != 0 || d[4] != 0 || d[5] != 1)
        return 7;
    p = stpncpy(e, "abcdef", 4);
    if (p != e + 4 || e[0] != 'a' || e[1] != 'b' || e[2] != 'c' || e[3] != 'd')
        return 8;

    q = memccpy(g, "abXcd", 'X', 5);
    if (q != g + 3 || g[0] != 'a' || g[1] != 'b' || g[2] != 'X')
        return 9;
    if (memccpy(g, "ab", 'Z', 2) != 0)
        return 10;
    if (memccpy(g, 0, 'Z', 0) != 0)
        return 11;
    if (write(1, "ok\n", 3) != 3)
        return 12;
    return 0;
}
