/* Included by filc_rt.c. Checked byte strings, search, and token
 * splits. */

int filc_strcoll(void *al, const char *a, void *bl, const char *b)
{
    filc_strlen(al, a);
    filc_strlen(bl, b);
    return strcoll(a, b);
}

/* n == 0 sizes the result and does not touch dest. */
size_t filc_strxfrm(void *dl, char *dest, void *sl, const char *src, size_t n)
{
    filc_strlen(sl, src);
    if (n)
        filc_check(dl, dest, n, 1);
    return strxfrm(dest, src, n);
}

/* Locale stays opaque bits and is not a filc object. glibc's
 * strcoll_l and strxfrm_l dereference the locale, so
 * LC_GLOBAL_LOCALE is the plain global-locale call instead.
 * n == 0 sizes the result and does not touch dest. */
int filc_strcoll_l(void *al, const char *a, void *bl, const char *b,
    locale_t loc)
{
    filc_strlen(al, a);
    filc_strlen(bl, b);
    if (loc == LC_GLOBAL_LOCALE)
        return strcoll(a, b);
    return strcoll_l(a, b, loc);
}

size_t filc_strxfrm_l(void *dl, char *dest, void *sl, const char *src,
    size_t n, locale_t loc)
{
    filc_strlen(sl, src);
    if (n)
        filc_check(dl, dest, n, 1);
    if (loc == LC_GLOBAL_LOCALE)
        return strxfrm(dest, src, n);
    return strxfrm_l(dest, src, n, loc);
}

int filc_strcmp(void *al, const char *a, void *bl, const char *b)
{
    for (;;) {
        unsigned char ca, cb;
        filc_check(al, (void *)a, 1, 0);
        filc_check(bl, (void *)b, 1, 0);
        ca = (unsigned char)*a;
        cb = (unsigned char)*b;
        if (ca != cb || ca == 0)
            return (int)ca - (int)cb;
        a++;
        b++;
    }
}

int filc_strncmp(void *al, const char *a, void *bl, const char *b, size_t n)
{
    size_t i;
    for (i = 0; i < n; i++) {
        unsigned char ca, cb;
        filc_check(al, (void *)(a + i), 1, 0);
        filc_check(bl, (void *)(b + i), 1, 0);
        ca = (unsigned char)a[i];
        cb = (unsigned char)b[i];
        if (ca != cb || ca == 0)
            return (int)ca - (int)cb;
    }
    return 0;
}

char *filc_strchr(void *lower, const char *s, int c)
{
    for (;;) {
        filc_check(lower, (void *)s, 1, 0);
        if (*s == (char)c) {
            filc_ret_cap = lower;
            return (char *)s;
        }
        if (*s == 0) {
            filc_ret_cap = NULL;
            return NULL;
        }
        s++;
    }
}

char *filc_strrchr(void *lower, const char *s, int c)
{
    const char *hit = NULL;
    for (;;) {
        filc_check(lower, (void *)s, 1, 0);
        if (*s == (char)c)
            hit = s;
        if (*s == 0)
            break;
        s++;
    }
    filc_ret_cap = hit ? lower : NULL;
    return (char *)hit;
}

/* BSD names. Same checks as strchr and strrchr. */
char *filc_index(void *lower, const char *s, int c)
{
    return filc_strchr(lower, s, c);
}

char *filc_rindex(void *lower, const char *s, int c)
{
    return filc_strrchr(lower, s, c);
}

/* The match, or the terminating NUL. Never a null pointer. */
char *filc_strchrnul(void *lower, const char *s, int c)
{
    for (;;) {
        filc_check(lower, (void *)s, 1, 0);
        if (*s == (char)c || *s == 0) {
            filc_ret_cap = lower;
            return (char *)s;
        }
        s++;
    }
}

wchar_t *filc_wcschr(void *lower, const wchar_t *s, wchar_t c)
{
    for (;;) {
        filc_check(lower, (void *)s, sizeof(wchar_t), 0);
        if (*s == c) {
            filc_ret_cap = lower;
            return (wchar_t *)s;
        }
        if (*s == 0) {
            filc_ret_cap = NULL;
            return NULL;
        }
        s++;
    }
}

wchar_t *filc_wcsrchr(void *lower, const wchar_t *s, wchar_t c)
{
    const wchar_t *hit = NULL;
    for (;;) {
        filc_check(lower, (void *)s, sizeof(wchar_t), 0);
        if (*s == c)
            hit = s;
        if (*s == 0)
            break;
        s++;
    }
    filc_ret_cap = hit ? lower : NULL;
    return (wchar_t *)hit;
}

wchar_t *filc_wcsstr(void *hl, const wchar_t *h, void *nl, const wchar_t *n)
{
    size_t nlen;
    nlen = filc_wcslen(nl, n);
    filc_check(hl, (void *)h, nlen ? sizeof(wchar_t) : 0, 0);
    if (nlen == 0) {
        filc_ret_cap = hl;
        return (wchar_t *)h;
    }
    for (;;) {
        size_t i;
        filc_check(hl, (void *)h, sizeof(wchar_t), 0);
        if (*h == 0) {
            filc_ret_cap = NULL;
            return NULL;
        }
        for (i = 0; i < nlen; i++) {
            filc_check(hl, (void *)(h + i), sizeof(wchar_t), 0);
            filc_check(nl, (void *)(n + i), sizeof(wchar_t), 0);
            if (h[i] != n[i])
                break;
        }
        if (i == nlen) {
            filc_ret_cap = hl;
            return (wchar_t *)h;
        }
        h++;
    }
}

void *filc_memchr(void *lower, const void *s, int c, size_t n)
{
    const unsigned char *p = (const unsigned char *)s;
    size_t i;
    for (i = 0; i < n; i++) {
        filc_check(lower, (void *)(p + i), 1, 0);
        if (p[i] == (unsigned char)c) {
            filc_ret_cap = lower;
            return (void *)(p + i);
        }
    }
    filc_ret_cap = NULL;
    return NULL;
}

/* The whole count is in bounds, even when the match is earlier. */
wchar_t *filc_wmemchr(void *lower, const wchar_t *s, wchar_t c, size_t n)
{
    size_t bytes = filc_wbytes(n);
    size_t i;
    filc_check(lower, (void *)s, bytes, 0);
    for (i = 0; i < n; i++) {
        if (s[i] == c) {
            filc_ret_cap = lower;
            return (wchar_t *)(s + i);
        }
    }
    filc_ret_cap = NULL;
    return NULL;
}

char *filc_strstr(void *hl, const char *h, void *nl, const char *n)
{
    size_t nlen;
    if (!n || !h) {
        filc_ret_cap = NULL;
        return NULL;
    }
    nlen = filc_strlen(nl, n);
    if (nlen == 0) {
        filc_ret_cap = hl;
        return (char *)h;
    }
    for (;;) {
        size_t i;
        filc_check(hl, (void *)h, 1, 0);
        if (*h == 0) {
            filc_ret_cap = NULL;
            return NULL;
        }
        for (i = 0; i < nlen; i++) {
            filc_check(hl, (void *)(h + i), 1, 0);
            filc_check(nl, (void *)(n + i), 1, 0);
            if (h[i] != n[i])
                break;
        }
        if (i == nlen) {
            filc_ret_cap = hl;
            return (char *)h;
        }
        h++;
    }
}

char *filc_strdup(void *lower, const char *s)
{
    size_t n = filc_strlen(lower, s);
    char *d = (char *)filc_malloc(n + 1);
    if (!d)
        return NULL;
    memcpy(d, s, n + 1);
    /* contents are bytes; no pointer caps to copy */
    return d;
}

static void filc_copy_range(void *dl, void *d, void *sl, void *s, size_t n)
{
    filc_lock();
    filc_copy_aux(dl, d, sl, s, n);
    filc_unlock();
}

/* n includes the terminator when the source had one. Overflow of the
 * checked length is reported as out of bounds rather than a wrapped size. */
static size_t filc_need_room(size_t have, size_t add)
{
    if (add > (size_t)-1 - have)
        filc_panic("out of bounds");
    return have + add;
}

char *filc_strcpy(void *dl, char *d, void *sl, const char *s)
{
    size_t n = filc_strlen(sl, s);
    filc_need_room(n, 1);
    filc_check(dl, d, n + 1, 1);
    memcpy(d, s, n + 1);
    filc_copy_range(dl, d, sl, (void *)s, n + 1);
    filc_ret_cap = dl;
    return d;
}

char *filc_strncpy(void *dl, char *d, void *sl, const char *s, size_t n)
{
    size_t i, copied = 0;
    filc_check(dl, d, n, 1);
    for (i = 0; i < n; i++) {
        filc_check(sl, (void *)(s + i), 1, 0);
        d[i] = s[i];
        copied = i + 1;
        if (s[i] == 0)
            break;
    }
    /* The pad is an integer fill. It does not clear capabilities. */
    for (; i < n; i++)
        d[i] = 0;
    filc_copy_range(dl, d, sl, (void *)s, copied);
    filc_ret_cap = dl;
    return d;
}

char *filc_strcat(void *dl, char *d, void *sl, const char *s)
{
    size_t dn = filc_strlen(dl, d);
    size_t sn = filc_strlen(sl, s);
    filc_need_room(dn, sn + 1);
    filc_check(dl, d + dn, sn + 1, 1);
    memcpy(d + dn, s, sn + 1);
    filc_copy_range(dl, d + dn, sl, (void *)s, sn + 1);
    filc_ret_cap = dl;
    return d;
}

char *filc_strncat(void *dl, char *d, void *sl, const char *s, size_t n)
{
    size_t dn, sn, i;
    dn = filc_strlen(dl, d);
    sn = 0;
    for (i = 0; i < n; i++) {
        filc_check(sl, (void *)(s + i), 1, 0);
        if (s[i] == 0)
            break;
        sn++;
    }
    filc_need_room(dn, sn + 1);
    filc_check(dl, d + dn, sn + 1, 1);
    if (sn)
        memcpy(d + dn, s, sn);
    d[dn + sn] = 0;
    filc_copy_range(dl, d + dn, sl, (void *)s, sn);
    filc_ret_cap = dl;
    return d;
}

/* The return is the length libc would report. n == 0 does not touch
 * dest, so a null dest is not checked. A nonzero n is n writable
 * bytes. Copied source bytes keep their capabilities. A truncated
 * NUL is an integer store and does not clear capabilities. */
size_t filc_strlcpy(void *dl, char *d, void *sl, const char *s, size_t n)
{
    size_t sn = filc_strlen(sl, s);
    size_t copy;

    if (!n)
        return sn;
    filc_check(dl, d, n, 1);
    copy = sn < n ? sn : n - 1;
    if (copy)
        memcpy(d, s, copy);
    d[copy] = 0;
    if (sn < n)
        filc_copy_range(dl, d, sl, (void *)s, copy + 1);
    else if (copy)
        filc_copy_range(dl, d, sl, (void *)s, copy);
    return sn;
}

size_t filc_strlcat(void *dl, char *d, void *sl, const char *s, size_t n)
{
    size_t sn = filc_strlen(sl, s);
    size_t dlen, room, copy;

    if (!n)
        return sn;
    filc_check(dl, d, n, 1);
    dlen = 0;
    while (dlen < n && d[dlen] != 0)
        dlen++;
    if (dlen == n)
        return n + sn;
    room = n - dlen - 1;
    copy = sn < room ? sn : room;
    if (copy)
        memcpy(d + dlen, s, copy);
    d[dlen + copy] = 0;
    if (sn <= room)
        filc_copy_range(dl, d + dlen, sl, (void *)s, copy + 1);
    else if (copy)
        filc_copy_range(dl, d + dlen, sl, (void *)s, copy);
    return dlen + sn;
}

size_t filc_strnlen(void *lower, const char *s, size_t n)
{
    size_t i;
    for (i = 0; i < n; i++) {
        filc_check(lower, (void *)(s + i), 1, 0);
        if (s[i] == 0)
            return i;
    }
    return n;
}

int filc_memcmp(void *al, const void *a, void *bl, const void *b, size_t n)
{
    filc_check(al, (void *)a, n, 0);
    filc_check(bl, (void *)b, n, 0);
    if (!n)
        return 0;
    return memcmp(a, b, n);
}

int filc_bcmp(void *al, const void *a, void *bl, const void *b, size_t n)
{
    return filc_memcmp(al, a, bl, b, n);
}

int filc_ffs(int i)
{
    return ffs(i);
}

int filc_ffsl(long i)
{
    return ffsl(i);
}

int filc_ffsll(long long i)
{
    return ffsll(i);
}

char *filc_strndup(void *lower, const char *s, size_t n)
{
    size_t len = filc_strnlen(lower, s, n);
    char *d;
    filc_need_room(len, 1);
    d = (char *)filc_malloc(len + 1);
    if (!d)
        return NULL;
    if (len)
        memcpy(d, s, len);
    d[len] = 0;
    return d;
}

/* Fresh heap object. Wide characters are integers, so no caps are copied. */
wchar_t *filc_wcsdup(void *lower, const wchar_t *s)
{
    size_t n = filc_wcslen(lower, s);
    size_t bytes;
    wchar_t *d;
    filc_need_room(n, 1);
    bytes = filc_wbytes(n + 1);
    d = (wchar_t *)filc_malloc(bytes);
    if (!d)
        return NULL;
    memcpy(d, s, bytes);
    return d;
}

/* Return the pointer to the written nul. The capability is still dest. */
char *filc_stpcpy(void *dl, char *d, void *sl, const char *s)
{
    size_t n = filc_strlen(sl, s);
    filc_strcpy(dl, d, sl, s);
    return d + n;
}

/* POSIX: pointer to the first written nul, or dest+n if none was written.
 * The pad zeros are an integer fill and do not clear capabilities. */
char *filc_stpncpy(void *dl, char *d, void *sl, const char *s, size_t n)
{
    size_t i, copied = 0;
    char *ret = d + n;
    filc_check(dl, d, n, 1);
    for (i = 0; i < n; i++) {
        filc_check(sl, (void *)(s + i), 1, 0);
        d[i] = s[i];
        copied = i + 1;
        if (s[i] == 0) {
            ret = d + i;
            break;
        }
    }
    for (; i < n; i++)
        d[i] = 0;
    filc_copy_range(dl, d, sl, (void *)s, copied);
    filc_ret_cap = dl;
    return ret;
}

static int filc_in_set(void *al, const char *acc, unsigned char ch)
{
    for (;;) {
        filc_check(al, (void *)acc, 1, 0);
        if (*acc == 0)
            return 0;
        if ((unsigned char)*acc == ch)
            return 1;
        acc++;
    }
}

size_t filc_strspn(void *sl, const char *s, void *al, const char *acc)
{
    size_t n = 0;
    for (;;) {
        unsigned char ch;
        filc_check(sl, (void *)(s + n), 1, 0);
        ch = (unsigned char)s[n];
        if (ch == 0 || !filc_in_set(al, acc, ch))
            return n;
        n++;
    }
}

size_t filc_strcspn(void *sl, const char *s, void *al, const char *rej)
{
    size_t n = 0;
    for (;;) {
        unsigned char ch;
        filc_check(sl, (void *)(s + n), 1, 0);
        ch = (unsigned char)s[n];
        if (ch == 0 || filc_in_set(al, rej, ch))
            return n;
        n++;
    }
}

char *filc_strpbrk(void *sl, const char *s, void *al, const char *acc)
{
    size_t n = 0;
    for (;;) {
        unsigned char ch;
        filc_check(sl, (void *)(s + n), 1, 0);
        ch = (unsigned char)s[n];
        if (ch == 0) {
            filc_ret_cap = NULL;
            return NULL;
        }
        if (filc_in_set(al, acc, ch)) {
            filc_ret_cap = sl;
            return (char *)(s + n);
        }
        n++;
    }
}

static int filc_win_set(void *al, const wchar_t *acc, wchar_t ch)
{
    for (;;) {
        filc_check(al, (void *)acc, sizeof(wchar_t), 0);
        if (*acc == 0)
            return 0;
        if (*acc == ch)
            return 1;
        acc++;
    }
}

size_t filc_wcsspn(void *sl, const wchar_t *s, void *al, const wchar_t *acc)
{
    size_t n = 0;
    for (;;) {
        wchar_t ch;
        filc_check(sl, (void *)(s + n), sizeof(wchar_t), 0);
        ch = s[n];
        if (ch == 0 || !filc_win_set(al, acc, ch))
            return n;
        n++;
    }
}

size_t filc_wcscspn(void *sl, const wchar_t *s, void *al, const wchar_t *rej)
{
    size_t n = 0;
    for (;;) {
        wchar_t ch;
        filc_check(sl, (void *)(s + n), sizeof(wchar_t), 0);
        ch = s[n];
        if (ch == 0 || filc_win_set(al, rej, ch))
            return n;
        n++;
    }
}

wchar_t *filc_wcspbrk(void *sl, const wchar_t *s, void *al, const wchar_t *acc)
{
    size_t n = 0;
    for (;;) {
        wchar_t ch;
        filc_check(sl, (void *)(s + n), sizeof(wchar_t), 0);
        ch = s[n];
        if (ch == 0) {
            filc_ret_cap = NULL;
            return NULL;
        }
        if (filc_win_set(al, acc, ch)) {
            filc_ret_cap = sl;
            return (wchar_t *)(s + n);
        }
        n++;
    }
}

void *filc_memccpy(void *dl, void *d, void *sl, const void *s, int c, size_t n)
{
    unsigned char *dd = (unsigned char *)d;
    const unsigned char *ss = (const unsigned char *)s;
    size_t i;
    if (n == 0) {
        filc_check(dl, d, 0, 1);
        filc_check(sl, (void *)s, 0, 0);
        filc_ret_cap = NULL;
        return NULL;
    }
    for (i = 0; i < n; i++) {
        filc_check(sl, (void *)(ss + i), 1, 0);
        filc_check(dl, dd + i, 1, 1);
        dd[i] = ss[i];
        if (ss[i] == (unsigned char)c) {
            filc_copy_range(dl, d, sl, (void *)s, i + 1);
            filc_ret_cap = dl;
            return dd + i + 1;
        }
    }
    filc_copy_range(dl, d, sl, (void *)s, n);
    filc_ret_cap = NULL;
    return NULL;
}

/* Integer fill of zeros. Capabilities stay, same as memset(0). */
void filc_explicit_bzero(void *dl, void *d, size_t n)
{
    filc_memset(dl, d, 0, n);
}

/* Scan one token. collapse skips leading delimiters (strtok). Otherwise
 * a leading delimiter is an empty token (strsep). *next is the resume
 * pointer, or NULL when the string is exhausted. A delimiter is replaced
 * with a nul; that write is checked. */
static char *filc_split_tok(void *sl, char *s, void *dl, const char *delim,
    int collapse, char **next)
{
    unsigned char ch;
    char *tok;
    if (!s) {
        *next = NULL;
        return NULL;
    }
    if (collapse) {
        for (;;) {
            filc_check(sl, s, 1, 0);
            ch = (unsigned char)*s;
            if (ch == 0) {
                *next = NULL;
                return NULL;
            }
            if (!filc_in_set(dl, delim, ch))
                break;
            s++;
        }
    }
    tok = s;
    for (;;) {
        filc_check(sl, s, 1, 0);
        ch = (unsigned char)*s;
        if (ch == 0) {
            *next = NULL;
            return tok;
        }
        if (filc_in_set(dl, delim, ch)) {
            filc_check(sl, s, 1, 1);
            *s = 0;
            *next = s + 1;
            return tok;
        }
        s++;
    }
}

static __thread char *filc_tok_s;
static __thread void *filc_tok_cap;

void filc_store_ptr(void *obj_lower, void *addr, void *val_lower, uintptr_t intval);

char *filc_strtok(void *sl, char *str, void *dl, const char *delim)
{
    char *next, *tok;
    if (!str) {
        str = filc_tok_s;
        sl = filc_tok_cap;
    }
    tok = filc_split_tok(sl, str, dl, delim, 1, &next);
    filc_tok_s = next;
    filc_tok_cap = next ? sl : NULL;
    filc_ret_cap = tok ? sl : NULL;
    return tok;
}

char *filc_strtok_r(void *sl, char *str, void *dl, const char *delim,
    void *pl, char **saveptr)
{
    char *next, *tok;
    if (!str) {
        filc_check(pl, saveptr, sizeof(char *), 0);
        str = *saveptr;
        sl = filc_load_cap(pl, saveptr);
    }
    tok = filc_split_tok(sl, str, dl, delim, 1, &next);
    if (next)
        filc_store_ptr(pl, saveptr, sl, (uintptr_t)next);
    else
        filc_store_ptr(pl, saveptr, NULL, 0);
    filc_ret_cap = tok ? sl : NULL;
    return tok;
}

/* Same split as strtok: leading delimiters collapse, and the separator
 * is overwritten with a wide NUL. *next is NULL when the string ends. */
static wchar_t *filc_wsplit_tok(void *sl, wchar_t *s, void *dl,
    const wchar_t *delim, wchar_t **next)
{
    wchar_t ch;
    wchar_t *tok;
    if (!s) {
        *next = NULL;
        return NULL;
    }
    for (;;) {
        filc_check(sl, s, sizeof(wchar_t), 0);
        ch = *s;
        if (ch == 0) {
            *next = NULL;
            return NULL;
        }
        if (!filc_win_set(dl, delim, ch))
            break;
        s++;
    }
    tok = s;
    for (;;) {
        filc_check(sl, s, sizeof(wchar_t), 0);
        ch = *s;
        if (ch == 0) {
            *next = NULL;
            return tok;
        }
        if (filc_win_set(dl, delim, ch)) {
            filc_check(sl, s, sizeof(wchar_t), 1);
            *s = 0;
            *next = s + 1;
            return tok;
        }
        s++;
    }
}

wchar_t *filc_wcstok(void *sl, wchar_t *str, void *dl, const wchar_t *delim,
    void *pl, wchar_t **saveptr)
{
    wchar_t *next, *tok;
    if (!str) {
        filc_check(pl, saveptr, sizeof(wchar_t *), 0);
        str = *saveptr;
        sl = filc_load_cap(pl, saveptr);
    }
    tok = filc_wsplit_tok(sl, str, dl, delim, &next);
    if (next)
        filc_store_ptr(pl, saveptr, sl, (uintptr_t)next);
    else
        filc_store_ptr(pl, saveptr, NULL, 0);
    filc_ret_cap = tok ? sl : NULL;
    return tok;
}

char *filc_strsep(void *pl, char **stringp, void *dl, const char *delim)
{
    char *s, *next, *tok;
    void *sl;
    filc_check(pl, stringp, sizeof(char *), 0);
    s = *stringp;
    if (!s) {
        filc_ret_cap = NULL;
        return NULL;
    }
    sl = filc_load_cap(pl, stringp);
    tok = filc_split_tok(sl, s, dl, delim, 0, &next);
    if (next)
        filc_store_ptr(pl, stringp, sl, (uintptr_t)next);
    else
        filc_store_ptr(pl, stringp, NULL, 0);
    filc_ret_cap = tok ? sl : NULL;
    return tok;
}
