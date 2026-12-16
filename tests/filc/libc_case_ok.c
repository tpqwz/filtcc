#include <string.h>
#include <strings.h>
#include <unistd.h>

/* ASCII case fold. The locale pointer is not a locale object. */
int main(void)
{
    char tiny[2];
    char hi[2];
    char lo[2];
    char loc;
    const char *hay = "xxAbCyy";
    char *p;
    int (*sc)(const char *, const char *);
    char *(*ss)(const char *, const char *);

    if (strcasecmp("AbC", "abc") != 0)
        return 3;
    if (strcasecmp("AbC", "abd") != -1)
        return 4;
    if (strcasecmp("ab", "abc") != -'c')
        return 5;
    tiny[0] = 'A';
    tiny[1] = 'B';
    if (strncasecmp(tiny, "zz", 0) != 0)
        return 6;
    if (strncasecmp("AbZ", "abc", 2) != 0)
        return 7;
    if (strncasecmp("AbZ", "abc", 3) == 0)
        return 8;
    hi[0] = (char)0xc1;
    hi[1] = 0;
    lo[0] = (char)0xe1;
    lo[1] = 0;
    if (strcasecmp(hi, lo) != (int)(0xc1 - 0xe1))
        return 9;
    p = strcasestr(hay, "abc");
    if (!p || p[-1] != 'x' || p[0] != 'A' || p[2] != 'C')
        return 10;
    if (strcasestr(hay, "nope") != 0)
        return 11;
    p = strcasestr(hay, "");
    if (p != hay || p[0] != 'x')
        return 12;
    if (strcasecmp_l("AbC", "abc", (void *)&loc) != 0)
        return 13;
    if (strncasecmp_l("AbZ", "abc", 2, (void *)&loc) != 0)
        return 14;
    if (strncasecmp_l(tiny, "zz", 0, (void *)&loc) != 0)
        return 15;
    sc = strcasecmp;
    if (sc("Hi", "hi") != 0)
        return 16;
    ss = strcasestr;
    p = ss(hay, "Yy");
    if (!p || p[0] != 'y' || p[-1] != 'C')
        return 17;
    if (write(1, "ok\n", 3) != 3)
        return 18;
    return 0;
}
