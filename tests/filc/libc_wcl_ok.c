#include <unistd.h>
#include <wctype.h>

/* C-locale wide classes. The locale argument is one byte and is not loaded. */
int main(void)
{
    char loc;
    wctype_t dig;
    wctype_t alp;
    wctype_t up;
    wctrans_t lo;
    wctrans_t hi;
    int (*dg)(wint_t, locale_t);
    wint_t (*tl)(wint_t, locale_t);
    wctype_t (*wt)(const char *, locale_t);
    wint_t (*tc)(wint_t, wctrans_t, locale_t);
    locale_t lp;

    lp = (locale_t)&loc;
    if (!iswdigit_l(L'5', lp) || iswdigit_l(L'a', lp))
        return 3;
    if (towlower_l(L'A', lp) != L'a' || towupper_l(L'b', lp) != L'B')
        return 4;
    if (towlower_l(L'5', lp) != L'5' || towupper_l(L'A', lp) != L'A')
        return 5;
    if (towlower_l(WEOF, lp) != WEOF || towupper_l(WEOF, lp) != WEOF)
        return 6;
    if (towlower_l(0xc1, lp) != 0xc1 || towupper_l(0xe1, lp) != 0xe1)
        return 7;
    if (!iswalnum_l(L'A', lp) || !iswalnum_l(L'9', lp) || iswalnum_l(L' ', lp))
        return 8;
    if (!iswalpha_l(L'Z', lp) || iswalpha_l(L'1', lp) || iswalpha_l(0x100, lp))
        return 9;
    if (!iswblank_l(L' ', lp) || !iswblank_l(L'\t', lp) || iswblank_l(L'\n', lp))
        return 10;
    if (!iswcntrl_l(L'\n', lp) || iswcntrl_l(L'a', lp))
        return 11;
    if (!iswgraph_l(L'!', lp) || iswgraph_l(L' ', lp))
        return 12;
    if (!iswlower_l(L'a', lp) || iswlower_l(L'A', lp))
        return 13;
    if (!iswprint_l(L' ', lp) || iswprint_l(L'\n', lp))
        return 14;
    if (!iswpunct_l(L'.', lp) || iswpunct_l(L'a', lp))
        return 15;
    if (!iswspace_l(L' ', lp) || !iswspace_l(L'\n', lp) || iswspace_l(L'a', lp))
        return 16;
    if (!iswupper_l(L'A', lp) || iswupper_l(L'a', lp))
        return 17;
    if (!iswxdigit_l(L'f', lp) || !iswxdigit_l(L'F', lp) || iswxdigit_l(L'g', lp))
        return 18;
    if (iswalnum_l(WEOF, lp) || iswalpha_l(WEOF, lp) || iswblank_l(WEOF, lp)
        || iswcntrl_l(WEOF, lp) || iswdigit_l(WEOF, lp) || iswgraph_l(WEOF, lp)
        || iswlower_l(WEOF, lp) || iswprint_l(WEOF, lp) || iswpunct_l(WEOF, lp)
        || iswspace_l(WEOF, lp) || iswupper_l(WEOF, lp) || iswxdigit_l(WEOF, lp))
        return 19;
    if (wctype_l("digit", lp) != 5 || wctype_l("alpha", lp) != 2)
        return 20;
    if (wctype_l("upper", lp) != 11 || wctype_l("nope", lp) != 0)
        return 21;
    if (wctype_l("", lp) != 0)
        return 22;
    dig = wctype_l("digit", lp);
    alp = wctype_l("alpha", lp);
    up = wctype_l("upper", lp);
    if (!iswctype_l(L'7', dig, lp) || iswctype_l(L'a', dig, lp))
        return 23;
    if (!iswctype_l(L'A', alp, lp) || iswctype_l(L'1', alp, lp))
        return 24;
    if (!iswctype_l(L'Q', up, lp) || iswctype_l(L'q', up, lp))
        return 25;
    if (iswctype_l(WEOF, alp, lp) || iswctype_l(L'A', 0, lp))
        return 26;
    if ((unsigned long)wctrans_l("tolower", lp) != 1
        || (unsigned long)wctrans_l("toupper", lp) != 2)
        return 27;
    if (wctrans_l("nope", lp) != 0)
        return 28;
    lo = wctrans_l("tolower", lp);
    hi = wctrans_l("toupper", lp);
    if (towctrans_l(L'A', lo, lp) != L'a' || towctrans_l(L'b', hi, lp) != L'B')
        return 29;
    if (towctrans_l(WEOF, lo, lp) != WEOF || towctrans_l(L'A', 0, lp) != L'A')
        return 30;
    if (towctrans_l(0xc1, lo, lp) != 0xc1)
        return 31;
    dg = iswdigit_l;
    tl = towlower_l;
    wt = wctype_l;
    tc = towctrans_l;
    if (!dg(L'0', lp) || dg(L'x', lp))
        return 32;
    if (tl(L'Z', lp) != L'z')
        return 33;
    if (wt("blank", lp) != 3 || wt("space", lp) != 10)
        return 34;
    lo = wctrans_l("tolower", lp);
    if (tc(L'M', lo, lp) != L'm')
        return 35;
    if (write(1, "ok\n", 3) != 3)
        return 36;
    return 0;
}
