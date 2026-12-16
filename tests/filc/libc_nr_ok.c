#include <errno.h>
#include <string.h>
#include <unistd.h>
#include <wchar.h>

/* The C locale stores one byte. A null destination does not move the source. */
int main(void)
{
    wchar_t d[8];
    char out[8];
    char src[] = "ab";
    char raw[2];
    char empty[1];
    char bad[3];
    const char *p;
    const wchar_t *wp;
    wchar_t ws[] = L"ab";
    wchar_t wraw[2];
    wchar_t wempty[1];
    wchar_t wbad[3];
    mbstate_t st;
    size_t r;
    size_t (*fn)(wchar_t *, const char **, size_t, size_t, mbstate_t *);
    size_t (*wfn)(char *, const wchar_t **, size_t, size_t, mbstate_t *);

    memset(&st, 0, sizeof st);
    d[0] = d[1] = d[2] = 9;
    p = src;
    errno = 7;
    r = mbsnrtowcs(d, &p, 1, 8, &st);
    if (r != 1 || p != src + 1 || d[0] != L'a' || d[1] != 9 || errno != 7)
        return 1;
    r = mbsnrtowcs(d, &p, 2, 8, &st);
    if (r != 1 || p != 0 || d[0] != L'b' || d[1] != 0 || errno != 7)
        return 2;

    memset(&st, 0, sizeof st);
    p = src;
    errno = 7;
    r = mbsnrtowcs(0, &p, 2, 0, &st);
    if (r != 2 || p != src || errno != 7)
        return 3;
    r = mbsnrtowcs(0, &p, 3, 0, &st);
    if (r != 2 || p != src || errno != 7)
        return 4;

    memset(&st, 0, sizeof st);
    d[0] = 9;
    p = src;
    errno = 7;
    r = mbsnrtowcs(d, &p, 2, 0, &st);
    if (r != 0 || p != src || d[0] != 9 || errno != 7)
        return 5;

    empty[0] = 0;
    memset(&st, 0, sizeof st);
    d[0] = 9;
    p = empty;
    errno = 7;
    r = mbsnrtowcs(d, &p, 1, 8, &st);
    if (r != 0 || p != 0 || d[0] != 0 || errno != 7)
        return 6;

    d[0] = d[1] = d[2] = 9;
    p = src;
    errno = 7;
    r = mbsnrtowcs(d, &p, 3, 8, 0);
    if (r != 2 || p != 0 || d[0] != L'a' || d[1] != L'b' || d[2] != 0
        || errno != 7)
        return 7;

    raw[0] = 'a';
    raw[1] = 'b';
    memset(&st, 0, sizeof st);
    d[0] = d[1] = d[2] = 9;
    p = raw;
    errno = 7;
    r = mbsnrtowcs(d, &p, 2, 8, &st);
    if (r != 2 || p != raw + 2 || d[0] != L'a' || d[1] != L'b' || d[2] != 9
        || errno != 7)
        return 8;

    memset(&st, 0, sizeof st);
    d[0] = d[1] = d[2] = 9;
    p = src;
    errno = 7;
    r = mbsnrtowcs(d, &p, 3, 2, &st);
    if (r != 2 || p != src + 2 || d[0] != L'a' || d[1] != L'b' || d[2] != 9
        || errno != 7)
        return 9;

    memset(&st, 0, sizeof st);
    d[0] = 9;
    p = src;
    errno = 7;
    r = mbsnrtowcs(d, &p, 0, 8, &st);
    if (r != 0 || p != src || d[0] != 9 || errno != 7)
        return 10;

    bad[0] = (char)0xff;
    bad[1] = 0;
    bad[2] = 0;
    memset(&st, 0, sizeof st);
    d[0] = 9;
    p = bad;
    errno = 7;
    r = mbsnrtowcs(d, &p, 2, 8, &st);
    if (r != (size_t)-1 || p != bad || d[0] != 9 || errno != 84)
        return 11;

    bad[0] = 'a';
    bad[1] = (char)0xff;
    bad[2] = 0;
    memset(&st, 0, sizeof st);
    d[0] = d[1] = d[2] = 9;
    p = bad;
    errno = 7;
    r = mbsnrtowcs(d, &p, 3, 8, &st);
    if (r != (size_t)-1 || p != bad + 1 || d[0] != L'a' || d[1] != 9
        || errno != 84)
        return 12;

    memset(&st, 0, sizeof st);
    p = bad;
    errno = 7;
    r = mbsnrtowcs(0, &p, 3, 0, &st);
    if (r != (size_t)-1 || p != bad || errno != 84)
        return 13;

    memset(&st, 0, sizeof st);
    out[0] = out[1] = out[2] = 9;
    wp = ws;
    errno = 7;
    r = wcsnrtombs(out, &wp, 1, 8, &st);
    if (r != 1 || wp != ws + 1 || out[0] != 'a' || out[1] != 9 || errno != 7)
        return 14;
    r = wcsnrtombs(out, &wp, 2, 8, &st);
    if (r != 1 || wp != 0 || out[0] != 'b' || out[1] != 0 || errno != 7)
        return 15;

    memset(&st, 0, sizeof st);
    wp = ws;
    errno = 7;
    r = wcsnrtombs(0, &wp, 3, 0, &st);
    if (r != 2 || wp != ws || errno != 7)
        return 16;

    wraw[0] = L'a';
    wraw[1] = L'b';
    memset(&st, 0, sizeof st);
    out[0] = out[1] = out[2] = 9;
    wp = wraw;
    errno = 7;
    r = wcsnrtombs(out, &wp, 2, 8, &st);
    if (r != 2 || wp != wraw + 2 || out[0] != 'a' || out[1] != 'b' || out[2] != 9
        || errno != 7)
        return 17;

    memset(&st, 0, sizeof st);
    out[0] = out[1] = out[2] = 9;
    wp = ws;
    errno = 7;
    r = wcsnrtombs(out, &wp, 3, 2, &st);
    if (r != 2 || wp != ws + 2 || out[0] != 'a' || out[1] != 'b' || out[2] != 9
        || errno != 7)
        return 18;

    wempty[0] = 0;
    memset(&st, 0, sizeof st);
    out[0] = 9;
    wp = wempty;
    errno = 7;
    r = wcsnrtombs(out, &wp, 1, 8, &st);
    if (r != 0 || wp != 0 || out[0] != 0 || errno != 7)
        return 19;

    memset(&st, 0, sizeof st);
    out[0] = 9;
    wp = ws;
    errno = 7;
    r = wcsnrtombs(out, &wp, 0, 8, &st);
    if (r != 0 || wp != ws || out[0] != 9 || errno != 7)
        return 20;

    memset(&st, 0, sizeof st);
    out[0] = 9;
    wp = ws;
    errno = 7;
    r = wcsnrtombs(out, &wp, 2, 0, &st);
    if (r != 0 || wp != ws || out[0] != 9 || errno != 7)
        return 21;

    wbad[0] = 200;
    wbad[1] = 0;
    wbad[2] = 0;
    memset(&st, 0, sizeof st);
    out[0] = 9;
    wp = wbad;
    errno = 7;
    r = wcsnrtombs(out, &wp, 2, 8, &st);
    if (r != (size_t)-1 || wp != wbad || out[0] != 9 || errno != 84)
        return 22;

    wbad[0] = L'a';
    wbad[1] = 200;
    wbad[2] = 0;
    memset(&st, 0, sizeof st);
    out[0] = out[1] = out[2] = 9;
    wp = wbad;
    errno = 7;
    r = wcsnrtombs(out, &wp, 3, 8, &st);
    if (r != (size_t)-1 || wp != wbad + 1 || out[0] != 'a' || out[1] != 9
        || errno != 84)
        return 23;

    memset(&st, 0, sizeof st);
    wp = wbad;
    errno = 7;
    r = wcsnrtombs(0, &wp, 3, 0, &st);
    if (r != (size_t)-1 || wp != wbad || errno != 84)
        return 24;

    fn = mbsnrtowcs;
    memset(&st, 0, sizeof st);
    d[0] = d[1] = d[2] = 9;
    p = src;
    errno = 7;
    r = fn(d, &p, 3, 8, &st);
    if (r != 2 || p != 0 || d[0] != L'a' || d[1] != L'b' || d[2] != 0
        || errno != 7)
        return 25;

    wfn = wcsnrtombs;
    memset(&st, 0, sizeof st);
    out[0] = out[1] = out[2] = 9;
    wp = ws;
    errno = 7;
    r = wfn(out, &wp, 3, 8, &st);
    if (r != 2 || wp != 0 || out[0] != 'a' || out[1] != 'b' || out[2] != 0
        || errno != 7)
        return 26;

    if (write(1, "ok\n", 3) != 3)
        return 27;
    return 0;
}
