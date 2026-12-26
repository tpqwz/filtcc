/* Included by filc_rt.c. Checked wide strings, multibyte conversion,
 * and wctype. */

static size_t filc_wbytes(size_t n)
{
    if (n > (size_t)-1 / sizeof(wchar_t))
        filc_panic("out of bounds");
    return n * sizeof(wchar_t);
}

size_t filc_wcslen(void *lower, const wchar_t *s)
{
    size_t n = 0;
    for (;;) {
        filc_check(lower, (void *)(s + n), sizeof(wchar_t), 0);
        if (s[n] == 0)
            return n;
        n++;
    }
}

size_t filc_wcsnlen(void *lower, const wchar_t *s, size_t n)
{
    size_t i;
    for (i = 0; i < n; i++) {
        filc_check(lower, (void *)(s + i), sizeof(wchar_t), 0);
        if (s[i] == 0)
            return i;
    }
    return n;
}

/* Defined with the byte copies. Wide copies call it for the size check. */
static size_t filc_need_room(size_t have, size_t add);

/* Wide copies are integer fills. They do not copy or clear capabilities. */
wchar_t *filc_wcscpy(void *dl, wchar_t *d, void *sl, const wchar_t *s)
{
    size_t n = filc_wcslen(sl, s);
    filc_need_room(n, 1);
    filc_check(dl, d, filc_wbytes(n + 1), 1);
    memcpy(d, s, filc_wbytes(n + 1));
    filc_ret_cap = dl;
    return d;
}

wchar_t *filc_wcsncpy(void *dl, wchar_t *d, void *sl, const wchar_t *s, size_t n)
{
    size_t i;
    filc_check(dl, d, filc_wbytes(n), 1);
    for (i = 0; i < n; i++) {
        filc_check(sl, (void *)(s + i), sizeof(wchar_t), 0);
        d[i] = s[i];
        if (s[i] == 0)
            break;
    }
    for (; i < n; i++)
        d[i] = 0;
    filc_ret_cap = dl;
    return d;
}

/* Return the written wide NUL. The capability stays the destination. */
wchar_t *filc_wcpcpy(void *dl, wchar_t *d, void *sl, const wchar_t *s)
{
    size_t n = filc_wcslen(sl, s);
    filc_need_room(n, 1);
    filc_check(dl, d, filc_wbytes(n + 1), 1);
    memcpy(d, s, filc_wbytes(n + 1));
    filc_ret_cap = dl;
    return d + n;
}

/* First written wide NUL, or dest+n if the source did not end. The
 * pad is an integer fill and does not clear capabilities. n == 0
 * does not read the source. */
wchar_t *filc_wcpncpy(void *dl, wchar_t *d, void *sl, const wchar_t *s,
    size_t n)
{
    size_t i;
    wchar_t *ret = d + n;
    filc_check(dl, d, filc_wbytes(n), 1);
    for (i = 0; i < n; i++) {
        filc_check(sl, (void *)(s + i), sizeof(wchar_t), 0);
        d[i] = s[i];
        if (s[i] == 0) {
            ret = d + i;
            break;
        }
    }
    for (; i < n; i++)
        d[i] = 0;
    filc_ret_cap = dl;
    return ret;
}

/* The return is the source length. n == 0 does not touch dest, so a
 * null dest is left for libc. A nonzero n is n writable wchar_t. */
size_t filc_wcslcpy(void *dl, wchar_t *d, void *sl, const wchar_t *s, size_t n)
{
    filc_wcslen(sl, s);
    if (n)
        filc_check(dl, d, filc_wbytes(n), 1);
    return wcslcpy(d, s, n);
}

size_t filc_wcslcat(void *dl, wchar_t *d, void *sl, const wchar_t *s, size_t n)
{
    filc_wcslen(sl, s);
    if (n)
        filc_check(dl, d, filc_wbytes(n), 1);
    return wcslcat(d, s, n);
}

wchar_t *filc_wcscat(void *dl, wchar_t *d, void *sl, const wchar_t *s)
{
    size_t dn = filc_wcslen(dl, d);
    size_t sn = filc_wcslen(sl, s);
    filc_need_room(dn, sn + 1);
    filc_check(dl, d + dn, filc_wbytes(sn + 1), 1);
    memcpy(d + dn, s, filc_wbytes(sn + 1));
    filc_ret_cap = dl;
    return d;
}

wchar_t *filc_wcsncat(void *dl, wchar_t *d, void *sl, const wchar_t *s, size_t n)
{
    size_t dn, sn, i;
    dn = filc_wcslen(dl, d);
    sn = 0;
    for (i = 0; i < n; i++) {
        filc_check(sl, (void *)(s + i), sizeof(wchar_t), 0);
        if (s[i] == 0)
            break;
        sn++;
    }
    filc_need_room(dn, sn + 1);
    filc_check(dl, d + dn, filc_wbytes(sn + 1), 1);
    if (sn)
        memcpy(d + dn, s, filc_wbytes(sn));
    d[dn + sn] = 0;
    filc_ret_cap = dl;
    return d;
}

int filc_wcscmp(void *al, const wchar_t *a, void *bl, const wchar_t *b)
{
    for (;;) {
        wchar_t ca, cb;
        filc_check(al, (void *)a, sizeof(wchar_t), 0);
        filc_check(bl, (void *)b, sizeof(wchar_t), 0);
        ca = *a;
        cb = *b;
        if (ca != cb || ca == 0)
            return (ca > cb) - (ca < cb);
        a++;
        b++;
    }
}

int filc_wcsncmp(void *al, const wchar_t *a, void *bl, const wchar_t *b, size_t n)
{
    size_t i;
    for (i = 0; i < n; i++) {
        wchar_t ca, cb;
        filc_check(al, (void *)(a + i), sizeof(wchar_t), 0);
        filc_check(bl, (void *)(b + i), sizeof(wchar_t), 0);
        ca = a[i];
        cb = b[i];
        if (ca != cb || ca == 0)
            return (ca > cb) - (ca < cb);
    }
    return 0;
}

/* A null dest is the sizing call. The source still needs a terminator.
 * A short n does not stop that walk. */
size_t filc_mbstowcs(void *dl, wchar_t *d, void *sl, const char *s, size_t n)
{
    if (d)
        filc_check(dl, d, filc_wbytes(n), 1);
    filc_strlen(sl, s);
    return mbstowcs(d, s, n);
}

size_t filc_wcstombs(void *dl, char *d, void *sl, const wchar_t *s, size_t n)
{
    if (d)
        filc_check(dl, d, n, 1);
    filc_wcslen(sl, s);
    return wcstombs(d, s, n);
}

/* Integer fills. A wchar count of zero is a size-0 check and does not
 * read. Overflow of n * sizeof(wchar_t) panics "out of bounds". */
wchar_t *filc_wmemcpy(void *dl, wchar_t *d, void *sl, const wchar_t *s, size_t n)
{
    size_t bytes = filc_wbytes(n);
    filc_check(dl, d, bytes, 1);
    filc_check(sl, (void *)s, bytes, 0);
    if (n)
        wmemcpy(d, s, n);
    filc_ret_cap = dl;
    return d;
}

wchar_t *filc_wmemmove(void *dl, wchar_t *d, void *sl, const wchar_t *s, size_t n)
{
    size_t bytes = filc_wbytes(n);
    filc_check(dl, d, bytes, 1);
    filc_check(sl, (void *)s, bytes, 0);
    if (n)
        wmemmove(d, s, n);
    filc_ret_cap = dl;
    return d;
}

wchar_t *filc_wmemset(void *dl, wchar_t *d, wchar_t c, size_t n)
{
    size_t bytes = filc_wbytes(n);
    filc_check(dl, d, bytes, 1);
    if (n)
        wmemset(d, c, n);
    filc_ret_cap = dl;
    return d;
}

int filc_wmemcmp(void *al, const wchar_t *a, void *bl, const wchar_t *b, size_t n)
{
    size_t bytes = filc_wbytes(n);
    filc_check(al, (void *)a, bytes, 0);
    filc_check(bl, (void *)b, bytes, 0);
    if (!n)
        return 0;
    return wmemcmp(a, b, n);
}

void filc_store_ptr(void *obj_lower, void *addr, void *val_lower, uintptr_t intval);

/* A null destination is the sizing call: glibc ignores len, leaves
 * *src alone, and still walks to the source terminator. Otherwise
 * len is the maximum number of wchar_t stored, including a finishing
 * NUL. The updated *src keeps the source capability, or is NULL. */
size_t filc_mbsrtowcs(void *dl, wchar_t *dst, void *spl, const char **src,
    size_t len, void *psl, mbstate_t *ps)
{
    const char *s, *before;
    void *scap;
    size_t n;

    if (!src)
        filc_panic("null capability");
    filc_check(spl, (void *)src, sizeof(*src), dst ? 1 : 0);
    s = *src;
    if (!s)
        filc_panic("null capability");
    scap = filc_load_cap(spl, (void *)src);
    filc_strlen(scap, s);
    if (dst)
        filc_check(dl, dst, filc_wbytes(len), 1);
    if (ps)
        filc_check(psl, ps, sizeof(*ps), 1);
    before = s;
    n = mbsrtowcs(dst, src, len, ps);
    if (dst && *src != before) {
        if (!*src)
            filc_store_ptr(spl, (void *)src, NULL, 0);
        else {
            filc_check(scap, (void *)*src, 1, 0);
            filc_store_ptr(spl, (void *)src, scap, (uintptr_t)*src);
        }
    }
    return n;
}

/* len counts bytes, including a finishing NUL when the conversion
 * completes inside that budget. */
size_t filc_wcsrtombs(void *dl, char *dst, void *spl, const wchar_t **src,
    size_t len, void *psl, mbstate_t *ps)
{
    const wchar_t *s, *before;
    void *scap;
    size_t n;

    if (!src)
        filc_panic("null capability");
    filc_check(spl, (void *)src, sizeof(*src), dst ? 1 : 0);
    s = *src;
    if (!s)
        filc_panic("null capability");
    scap = filc_load_cap(spl, (void *)src);
    filc_wcslen(scap, s);
    if (dst)
        filc_check(dl, dst, len, 1);
    if (ps)
        filc_check(psl, ps, sizeof(*ps), 1);
    before = s;
    n = wcsrtombs(dst, src, len, ps);
    if (dst && *src != before) {
        if (!*src)
            filc_store_ptr(spl, (void *)src, NULL, 0);
        else {
            filc_check(scap, (void *)*src, sizeof(wchar_t), 0);
            filc_store_ptr(spl, (void *)src, scap, (uintptr_t)*src);
        }
    }
    return n;
}

/* nms is the only source range. A missing terminator inside it is
 * legal. The updated pointer may be one past that range, so the
 * store checks size 0. A null destination does not update *src. */
size_t filc_mbsnrtowcs(void *dl, wchar_t *dst, void *spl, const char **src,
    size_t nms, size_t len, void *psl, mbstate_t *ps)
{
    const char *s, *before;
    void *scap;
    size_t n;

    if (!src)
        filc_panic("null capability");
    filc_check(spl, (void *)src, sizeof(*src), dst ? 1 : 0);
    s = *src;
    if (!s)
        filc_panic("null capability");
    scap = filc_load_cap(spl, (void *)src);
    filc_check(scap, (void *)s, nms, 0);
    if (dst)
        filc_check(dl, dst, filc_wbytes(len), 1);
    if (ps)
        filc_check(psl, ps, sizeof(*ps), 1);
    before = s;
    n = mbsnrtowcs(dst, src, nms, len, ps);
    if (dst && *src != before) {
        if (!*src)
            filc_store_ptr(spl, (void *)src, NULL, 0);
        else {
            filc_check(scap, (void *)*src, 0, 0);
            filc_store_ptr(spl, (void *)src, scap, (uintptr_t)*src);
        }
    }
    return n;
}

/* nwc counts wchar_t in the source. len counts destination bytes. */
size_t filc_wcsnrtombs(void *dl, char *dst, void *spl, const wchar_t **src,
    size_t nwc, size_t len, void *psl, mbstate_t *ps)
{
    const wchar_t *s, *before;
    void *scap;
    size_t n;

    if (!src)
        filc_panic("null capability");
    filc_check(spl, (void *)src, sizeof(*src), dst ? 1 : 0);
    s = *src;
    if (!s)
        filc_panic("null capability");
    scap = filc_load_cap(spl, (void *)src);
    filc_check(scap, (void *)s, nwc ? filc_wbytes(nwc) : 0, 0);
    if (dst)
        filc_check(dl, dst, len, 1);
    if (ps)
        filc_check(psl, ps, sizeof(*ps), 1);
    before = s;
    n = wcsnrtombs(dst, src, nwc, len, ps);
    if (dst && *src != before) {
        if (!*src)
            filc_store_ptr(spl, (void *)src, NULL, 0);
        else {
            filc_check(scap, (void *)*src, 0, 0);
            filc_store_ptr(spl, (void *)src, scap, (uintptr_t)*src);
        }
    }
    return n;
}

/* n is the only source range. A null source is the POSIX reset: the
 * destination and the count are ignored. A null destination converts
 * without storing. A null state uses libc's internal state. */
size_t filc_mbrtowc(void *dl, wchar_t *pwc, void *sl, const char *s,
    size_t n, void *pl, mbstate_t *ps)
{
    if (s) {
        filc_check(sl, (void *)s, n, 0);
        if (pwc)
            filc_check(dl, pwc, sizeof(wchar_t), 1);
    }
    if (ps)
        filc_check(pl, ps, sizeof(*ps), 1);
    return mbrtowc(pwc, s, n, ps);
}

/* A null destination is the reset and ignores wc. Otherwise the
 * caller must have room for the longest multibyte character. */
size_t filc_wcrtomb(void *dl, char *s, wchar_t wc, void *pl, mbstate_t *ps)
{
    if (s)
        filc_check(dl, s, (size_t)MB_CUR_MAX, 1);
    if (ps)
        filc_check(pl, ps, sizeof(*ps), 1);
    return wcrtomb(s, wc, ps);
}

size_t filc_mbrlen(void *sl, const char *s, size_t n, void *pl, mbstate_t *ps)
{
    if (!s)
        filc_panic("null capability");
    filc_check(sl, (void *)s, n, 0);
    if (ps)
        filc_check(pl, ps, sizeof(*ps), 1);
    return mbrlen(s, n, ps);
}

int filc_mbsinit(void *pl, const mbstate_t *ps)
{
    if (ps)
        filc_check(pl, (void *)ps, sizeof(*ps), 0);
    return mbsinit(ps);
}

/* One character code. ASCII stays in range; anything else is libc's answer. */
wint_t filc_btowc(int c)
{
    return btowc(c);
}

int filc_wctob(wint_t wc)
{
    return wctob(wc);
}

wint_t filc_towlower(wint_t wc)
{
    return towlower(wc);
}

wint_t filc_towupper(wint_t wc)
{
    return towupper(wc);
}

/* glibc dereferences the locale, so the sentinel is the plain call. */
wint_t filc_towlower_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return towlower(wc);
    return towlower_l(wc, loc);
}

wint_t filc_towupper_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return towupper(wc);
    return towupper_l(wc, loc);
}

int filc_iswalnum(wint_t wc) { return iswalnum(wc); }
int filc_iswalpha(wint_t wc) { return iswalpha(wc); }
int filc_iswcntrl(wint_t wc) { return iswcntrl(wc); }
int filc_iswdigit(wint_t wc) { return iswdigit(wc); }
int filc_iswgraph(wint_t wc) { return iswgraph(wc); }
int filc_iswlower(wint_t wc) { return iswlower(wc); }
int filc_iswprint(wint_t wc) { return iswprint(wc); }
int filc_iswpunct(wint_t wc) { return iswpunct(wc); }
int filc_iswspace(wint_t wc) { return iswspace(wc); }
int filc_iswupper(wint_t wc) { return iswupper(wc); }
int filc_iswxdigit(wint_t wc) { return iswxdigit(wc); }
int filc_iswblank(wint_t wc) { return iswblank(wc); }

/* glibc dereferences the locale, so the sentinel is the plain call. */
int filc_iswalnum_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return iswalnum(wc);
    return iswalnum_l(wc, loc);
}
int filc_iswalpha_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return iswalpha(wc);
    return iswalpha_l(wc, loc);
}
int filc_iswcntrl_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return iswcntrl(wc);
    return iswcntrl_l(wc, loc);
}
int filc_iswdigit_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return iswdigit(wc);
    return iswdigit_l(wc, loc);
}
int filc_iswgraph_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return iswgraph(wc);
    return iswgraph_l(wc, loc);
}
int filc_iswlower_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return iswlower(wc);
    return iswlower_l(wc, loc);
}
int filc_iswprint_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return iswprint(wc);
    return iswprint_l(wc, loc);
}
int filc_iswpunct_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return iswpunct(wc);
    return iswpunct_l(wc, loc);
}
int filc_iswspace_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return iswspace(wc);
    return iswspace_l(wc, loc);
}
int filc_iswupper_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return iswupper(wc);
    return iswupper_l(wc, loc);
}
int filc_iswxdigit_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return iswxdigit(wc);
    return iswxdigit_l(wc, loc);
}
int filc_iswblank_l(wint_t wc, locale_t loc)
{
    if (loc == LC_GLOBAL_LOCALE)
        return iswblank(wc);
    return iswblank_l(wc, loc);
}

wctype_t filc_wctype(void *pl, const char *property)
{
    filc_strlen(pl, property);
    return wctype(property);
}

int filc_iswctype(wint_t wc, wctype_t desc)
{
    return iswctype(wc, desc);
}

wctrans_t filc_wctrans(void *pl, const char *property)
{
    filc_strlen(pl, property);
    return wctrans(property);
}

wint_t filc_towctrans(wint_t wc, wctrans_t desc)
{
    return towctrans(wc, desc);
}

/* Locale stays opaque bits. glibc's wctype_l and wctrans_l
 * dereference it, so LC_GLOBAL_LOCALE is the plain constructor.
 * iswctype_l and towctrans_l accept the sentinel. The descriptor
 * is not a filc object. */
wctype_t filc_wctype_l(void *pl, const char *property, locale_t loc)
{
    filc_strlen(pl, property);
    if (loc == LC_GLOBAL_LOCALE)
        return wctype(property);
    return wctype_l(property, loc);
}

int filc_iswctype_l(wint_t wc, wctype_t desc, locale_t loc)
{
    return iswctype_l(wc, desc, loc);
}

wctrans_t filc_wctrans_l(void *pl, const char *property, locale_t loc)
{
    filc_strlen(pl, property);
    if (loc == LC_GLOBAL_LOCALE)
        return wctrans(property);
    return wctrans_l(property, loc);
}

wint_t filc_towctrans_l(wint_t wc, wctrans_t desc, locale_t loc)
{
    return towctrans_l(wc, desc, loc);
}

/* A null source is the reset: the count is ignored. */
int filc_mblen(void *sl, const char *s, size_t n)
{
    if (s)
        filc_check(sl, (void *)s, n, 0);
    return mblen(s, n);
}

/* A null source is the reset: destination and count are ignored. */
int filc_mbtowc(void *dl, wchar_t *pwc, void *sl, const char *s, size_t n)
{
    if (s) {
        filc_check(sl, (void *)s, n, 0);
        if (pwc)
            filc_check(dl, pwc, sizeof(wchar_t), 1);
    }
    return mbtowc(pwc, s, n);
}

/* A null destination is the reset. Otherwise reserve MB_CUR_MAX. */
int filc_wctomb(void *dl, char *s, wchar_t wc)
{
    if (s)
        filc_check(dl, s, (size_t)MB_CUR_MAX, 1);
    return wctomb(s, wc);
}

int filc_wcwidth(wchar_t wc)
{
    return wcwidth(wc);
}

/* Read at most n wchar_t. A wide NUL ends the check early. */
int filc_wcswidth(void *sl, const wchar_t *s, size_t n)
{
    size_t i;
    for (i = 0; i < n; i++) {
        filc_check(sl, (void *)(s + i), sizeof(wchar_t), 0);
        if (s[i] == 0)
            break;
    }
    return wcswidth(s, n);
}

int filc_wcscoll(void *al, const wchar_t *a, void *bl, const wchar_t *b)
{
    filc_wcslen(al, a);
    filc_wcslen(bl, b);
    return wcscoll(a, b);
}

int filc_wcscasecmp(void *al, const wchar_t *a, void *bl, const wchar_t *b)
{
    filc_wcslen(al, a);
    filc_wcslen(bl, b);
    return wcscasecmp(a, b);
}

int filc_wcsncasecmp(void *al, const wchar_t *a, void *bl, const wchar_t *b,
    size_t n)
{
    filc_wcsnlen(al, a, n);
    filc_wcsnlen(bl, b, n);
    return wcsncasecmp(a, b, n);
}

/* n == 0 sizes the result and does not touch dest. */
size_t filc_wcsxfrm(void *dl, wchar_t *dest, void *sl, const wchar_t *src,
    size_t n)
{
    filc_wcslen(sl, src);
    if (n)
        filc_check(dl, dest, filc_wbytes(n), 1);
    return wcsxfrm(dest, src, n);
}

/* Locale stays opaque bits and is not a filc object. glibc's wide
 * *_l forms dereference the locale, so LC_GLOBAL_LOCALE is the plain
 * global-locale call instead. n == 0 does not read. wcsxfrm_l with
 * n == 0 does not touch dest. */
int filc_wcscoll_l(void *al, const wchar_t *a, void *bl, const wchar_t *b,
    locale_t loc)
{
    filc_wcslen(al, a);
    filc_wcslen(bl, b);
    if (loc == LC_GLOBAL_LOCALE)
        return wcscoll(a, b);
    return wcscoll_l(a, b, loc);
}

int filc_wcscasecmp_l(void *al, const wchar_t *a, void *bl, const wchar_t *b,
    locale_t loc)
{
    filc_wcslen(al, a);
    filc_wcslen(bl, b);
    if (loc == LC_GLOBAL_LOCALE)
        return wcscasecmp(a, b);
    return wcscasecmp_l(a, b, loc);
}

int filc_wcsncasecmp_l(void *al, const wchar_t *a, void *bl, const wchar_t *b,
    size_t n, locale_t loc)
{
    filc_wcsnlen(al, a, n);
    filc_wcsnlen(bl, b, n);
    if (loc == LC_GLOBAL_LOCALE)
        return wcsncasecmp(a, b, n);
    return wcsncasecmp_l(a, b, n, loc);
}

size_t filc_wcsxfrm_l(void *dl, wchar_t *dest, void *sl, const wchar_t *src,
    size_t n, locale_t loc)
{
    filc_wcslen(sl, src);
    if (n)
        filc_check(dl, dest, filc_wbytes(n), 1);
    if (loc == LC_GLOBAL_LOCALE)
        return wcsxfrm(dest, src, n);
    return wcsxfrm_l(dest, src, n, loc);
}
