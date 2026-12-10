/* Happy path for memchr, strstr, strspn, strcspn, and strpbrk. */
extern void *malloc(unsigned long);
extern long write(int, const void *, unsigned long);
extern void *memchr(const void *, int, unsigned long);
extern char *strstr(const char *, const char *);
extern unsigned long strspn(const char *, const char *);
extern unsigned long strcspn(const char *, const char *);
extern char *strpbrk(const char *, const char *);

int main(void)
{
    char *s, *p, *aaa;
    unsigned char *b;
    static const char msg[] = "ok\n";

    s = malloc(4);
    s[0] = 'a';
    s[1] = 'b';
    s[2] = 'c';
    s[3] = 0;
    if (memchr(s, 'z', 0) || memchr(0, 'a', 0))
        return 2;
    p = memchr(s, 'b', 3);
    if (!p || p[0] != 'b' || p[-1] != 'a' || p[1] != 'c')
        return 3;
    if (memchr(s, 'z', 3))
        return 4;
    b = malloc(2);
    b[0] = 0x80;
    b[1] = 0x01;
    p = memchr(b, 0x80, 2);
    if (p != (char *)b)
        return 5;
    p = memchr(b, 0x01, 2);
    if (!p || (unsigned char)p[0] != 0x01 || (unsigned char)p[-1] != 0x80)
        return 6;

    p = strstr(s, "");
    if (p != s || p[0] != 'a')
        return 7;
    p = strstr(s, "bc");
    if (!p || p[0] != 'b' || p[-1] != 'a' || p[1] != 'c')
        return 8;
    if (strstr(s, "zz") || strstr(s, "abcd") || strstr("", "a"))
        return 9;
    aaa = malloc(4);
    aaa[0] = 'a';
    aaa[1] = 'a';
    aaa[2] = 'a';
    aaa[3] = 0;
    p = strstr(aaa, "aa");
    if (p != aaa || p[2] != 'a')
        return 10;

    if (strspn(s, "ab") != 2 || strspn(s, "") != 0 || strspn("", "a") != 0)
        return 11;
    if (strcspn(s, "c") != 2 || strcspn(s, "") != 3 || strcspn("", "a") != 0)
        return 12;
    p = strpbrk(s, "c");
    if (!p || p[0] != 'c' || p[-1] != 'b')
        return 13;
    if (strpbrk(s, "z") || strpbrk(s, ""))
        return 14;

    b = malloc(3);
    b[0] = 0x80;
    b[1] = 'x';
    b[2] = 0;
    if (strspn((char *)b, "\x80") != 1)
        return 15;
    p = strpbrk((char *)b, "\x80");
    if (p != (char *)b)
        return 16;

    if (write(1, msg, 3) != 3)
        return 17;
    return 0;
}
