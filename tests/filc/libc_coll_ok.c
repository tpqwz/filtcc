#include <locale.h>
#include <string.h>
#include <unistd.h>
#include <wchar.h>

static int eq(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

/* Collation ignores the locale pointer and matches the C-locale order. */
int main(void)
{
    char dest[8];
    char hold[8];
    int wa[4];
    int wb[4];
    int wd[4];
    int i;
    char *msg;
    locale_t nowhere = (locale_t)1;

    if (strcoll("a", "b") >= 0 || strcoll("a", "b") != strcoll_l("a", "b", 0))
        return 2;
    if (strcoll_l("a", "b", nowhere) >= 0)
        return 3;
    if (strcoll_l("b", "a", 0) <= 0)
        return 4;
    if (strcoll_l("aa", "aa", nowhere) != 0)
        return 5;
    if (strcoll_l("\xff", "\x01", 0) <= 0)
        return 6;
    for (i = 0; i < 8; i++)
        dest[i] = 0x5a;
    if (strxfrm_l(dest, "ab", 0, nowhere) != 2)
        return 7;
    for (i = 0; i < 8; i++)
        if ((unsigned char)dest[i] != 0x5a)
            return 8;
    if (strxfrm_l(dest, "ab", 8, 0) != 2 || dest[0] != 'a' || dest[1] != 'b'
        || dest[2] != 0)
        return 9;
    for (i = 0; i < 8; i++)
        hold[i] = 0x5a;
    if (strxfrm_l(hold, "ab", 1, 0) != 2 || hold[0] != 'a'
        || (unsigned char)hold[1] != 0x5a)
        return 10;
    msg = strerror_l(2, nowhere);
    if (!msg || !eq(msg, strerror(2)) || !eq(msg, "No such file or directory"))
        return 11;
    msg = strerror_l(9999, 0);
    if (!msg || !eq(msg, "Unknown error 9999"))
        return 12;
    wa[0] = 'a';
    wa[1] = 0;
    wb[0] = 'b';
    wb[1] = 0;
    if (wcscoll(wa, wb) >= 0 || wcscoll(wa, wb) != wcscoll_l(wa, wb, nowhere))
        return 13;
    if (wcscoll_l(wb, wa, 0) <= 0 || wcscoll_l(wa, wa, 0) != 0)
        return 14;
    wa[0] = 200;
    wb[0] = 20;
    if (wcscoll_l(wa, wb, nowhere) <= 0)
        return 15;
    wa[0] = 'a';
    wa[1] = 'b';
    wa[2] = 0;
    for (i = 0; i < 4; i++)
        wd[i] = 0x5a5a5a5a;
    if (wcsxfrm_l(wd, wa, 0, nowhere) != 2 || wd[0] != 0x5a5a5a5a)
        return 16;
    if (wcsxfrm_l(wd, wa, 4, 0) != 2 || wd[0] != 'a' || wd[1] != 'b' || wd[2] != 0)
        return 17;
    if (write(1, "ok\n", 3) != 3)
        return 18;
    return 0;
}
