void bzero(void *, unsigned long);
void explicit_bzero(void *, unsigned long);
void bcopy(const void *, void *, unsigned long);
int bcmp(const void *, const void *, unsigned long);
char *index(const char *, int);
char *rindex(const char *, int);
void *mempcpy(void *, const void *, unsigned long);
char *strchrnul(const char *, int);
char *strsep(char **, const char *);
unsigned long strlcpy(char *, const char *, unsigned long);
unsigned long strlcat(char *, const char *, unsigned long);
unsigned long wcsnlen(const int *, unsigned long);
int *wcsdup(const int *);
int *wcpcpy(int *, const int *);
int *wcpncpy(int *, const int *, unsigned long);
void free(void *);
long write(int, const void *, unsigned long);

/* BSD and bounded copies. A count of zero does not read. bcopy takes
 * the source first. */
int main(void)
{
    unsigned long (*sl)(char *, const char *, unsigned long);
    unsigned long (*wn)(const int *, unsigned long);
    char z[4];
    char big[8];
    char mark[4];
    char buf[8];
    char *p;
    char *t;
    const char *s;
    int w[8];
    int d[8];
    int *wp;
    int i;

    sl = strlcpy;
    wn = wcsnlen;

    for (i = 0; i < 4; i++)
        z[i] = 1;
    bzero(z, 4);
    if (z[0] || z[1] || z[2] || z[3])
        return 1;
    z[0] = 7;
    bzero(z, 0);
    if (z[0] != 7)
        return 2;
    bzero(0, 0);

    for (i = 0; i < 4; i++)
        z[i] = 1;
    explicit_bzero(z, 4);
    if (z[0] || z[1] || z[2] || z[3])
        return 3;
    z[0] = 7;
    explicit_bzero(z, 0);
    if (z[0] != 7)
        return 4;
    explicit_bzero(0, 0);

    if (bcmp("ab", "ab", 2) != 0 || bcmp("ac", "ab", 2) <= 0)
        return 5;
    if (bcmp("ab", "ac", 2) >= 0 || bcmp(0, 0, 0) != 0)
        return 6;

    for (i = 0; i < 6; i++)
        big[i] = "abcdef"[i];
    bcopy(big + 2, big, 4);
    if (big[0] != 'c' || big[1] != 'd' || big[2] != 'e' || big[3] != 'f')
        return 7;
    for (i = 0; i < 6; i++)
        big[i] = "abcdef"[i];
    bcopy(big, big + 2, 4);
    if (big[2] != 'a' || big[3] != 'b' || big[4] != 'c' || big[5] != 'd')
        return 8;
    bcopy(0, 0, 0);

    s = "abac";
    if (index(s, 'a') != s || index(s, 'c') != s + 3 || index(s, 'z') != 0)
        return 9;
    if (index(s, 0) != s + 4)
        return 10;
    if (rindex(s, 'a') != s + 2 || rindex(s, 'z') != 0 || rindex(s, 0) != s + 4)
        return 11;

    p = mempcpy(big, "xy", 2);
    if (p != big + 2 || big[0] != 'x' || big[1] != 'y')
        return 12;
    if (mempcpy(big, 0, 0) != big)
        return 13;

    if (strchrnul(s, 'c') != s + 3 || strchrnul(s, 'z') != s + 4)
        return 14;

    buf[0] = 'a';
    buf[1] = ':';
    buf[2] = 'b';
    buf[3] = ':';
    buf[4] = 0;
    p = buf;
    t = strsep(&p, ":");
    if (!t || t[0] != 'a' || t[1] != 0 || p != buf + 2)
        return 15;
    t = strsep(&p, ":");
    if (!t || t[0] != 'b' || t[1] != 0 || p != buf + 4)
        return 16;
    t = strsep(&p, ":");
    if (!t || t[0] != 0 || p != 0)
        return 17;
    if (strsep(&p, ":") != 0)
        return 18;
    buf[0] = 'q';
    buf[1] = 0;
    p = buf;
    t = strsep(&p, "");
    if (t != buf || t[0] != 'q' || p != 0)
        return 19;

    mark[0] = 9;
    if (sl(mark, "hi", 0) != 2 || mark[0] != 9)
        return 20;
    if (strlcpy(big, "hello", 4) != 5)
        return 21;
    if (big[0] != 'h' || big[1] != 'e' || big[2] != 'l' || big[3] != 0)
        return 22;

    big[0] = 'a';
    big[1] = 0;
    if (strlcat(big, "bc", 8) != 3)
        return 23;
    if (big[0] != 'a' || big[1] != 'b' || big[2] != 'c' || big[3] != 0)
        return 24;
    for (i = 0; i < 4; i++)
        mark[i] = 'x';
    if (strlcat(mark, "z", 4) != 5 || mark[0] != 'x')
        return 25;
    mark[0] = 9;
    if (strlcat(mark, "hi", 0) != 2 || mark[0] != 9)
        return 26;

    for (i = 0; i < 8; i++)
        w[i] = 0;
    w[0] = 'a';
    w[1] = 'b';
    w[2] = 'a';
    if (wn(w, 10) != 3 || wcsnlen(w, 2) != 2 || wcsnlen(0, 0) != 0)
        return 27;
    wp = wcsdup(w);
    if (!wp || wp[0] != 'a' || wp[1] != 'b' || wp[2] != 'a' || wp[3] != 0)
        return 28;
    free(wp);
    wp = wcpcpy(d, w);
    if (wp != d + 3 || d[0] != 'a' || d[3] != 0)
        return 29;
    for (i = 0; i < 8; i++)
        d[i] = 1;
    wp = wcpncpy(d, w, 2);
    if (wp != d + 2 || d[0] != 'a' || d[1] != 'b')
        return 30;
    for (i = 0; i < 8; i++)
        d[i] = 1;
    wp = wcpncpy(d, w, 5);
    if (wp != d + 3 || d[3] != 0 || d[4] != 0 || d[5] != 1)
        return 31;

    if (write(1, "ok\n", 3) != 3)
        return 32;
    return 0;
}
