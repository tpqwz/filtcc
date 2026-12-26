/* Included by filc_rt.c. Checked strftime, strptime, and the tm
 * helpers. */


/* %Z reads tm_zone when that field is set. %%Z is a literal.
 * Flags, a width, and an E or O modifier may sit in front of Z. */
static int filc_fmt_uses_zone(const char *s)
{
    while (s && *s) {
        if (*s != '%') {
            s++;
            continue;
        }
        s++;
        if (*s == '%') {
            s++;
            continue;
        }
        while (*s == '-' || *s == '_' || *s == '0' || *s == '^' || *s == '#')
            s++;
        while (*s >= '0' && *s <= '9')
            s++;
        if (*s == 'E' || *s == 'O')
            s++;
        if (*s == 'Z')
            return 1;
        if (*s)
            s++;
    }
    return 0;
}

static int filc_wfmt_uses_zone(const wchar_t *s)
{
    while (s && *s) {
        if (*s != L'%') {
            s++;
            continue;
        }
        s++;
        if (*s == L'%') {
            s++;
            continue;
        }
        while (*s == L'-' || *s == L'_' || *s == L'0' || *s == L'^'
            || *s == L'#')
            s++;
        while (*s >= L'0' && *s <= L'9')
            s++;
        if (*s == L'E' || *s == L'O')
            s++;
        if (*s == L'Z')
            return 1;
        if (*s)
            s++;
    }
    return 0;
}

/* A null tm_zone lets glibc use its own name. A set field is a
 * caller string, so it needs a terminator before glibc reads it. */
static void filc_check_tm_zone(void *tl, const struct tm *tp)
{
    const char *z;
    void *zl;
    if (!tp)
        return;
    z = tp->tm_zone;
    if (!z)
        return;
    zl = filc_load_cap(tl, (void *)&tp->tm_zone);
    filc_strlen(zl, z);
}

/* maxsize == 0 does not touch dest. The format needs a wide
 * terminator. The whole struct tm is read. %Z checks tm_zone.
 * glibc's wcsftime_l dereferences the locale, so
 * LC_GLOBAL_LOCALE is the plain call. */
static void filc_wcsftime_check(void *dl, wchar_t *s, size_t maxsize,
    void *fl, const wchar_t *format, void *tl, const struct tm *tp)
{
    filc_wcslen(fl, format);
    filc_check(tl, (void *)tp, sizeof(*tp), 0);
    if (filc_wfmt_uses_zone(format))
        filc_check_tm_zone(tl, tp);
    if (maxsize)
        filc_check(dl, s, filc_wbytes(maxsize), 1);
}

size_t filc_wcsftime(void *dl, wchar_t *s, size_t maxsize,
    void *fl, const wchar_t *format, void *tl, const struct tm *tp)
{
    filc_wcsftime_check(dl, s, maxsize, fl, format, tl, tp);
    return wcsftime(s, maxsize, format, tp);
}

size_t filc_wcsftime_l(void *dl, wchar_t *s, size_t maxsize,
    void *fl, const wchar_t *format, void *tl, const struct tm *tp,
    locale_t loc)
{
    filc_wcsftime_check(dl, s, maxsize, fl, format, tl, tp);
    if (loc == LC_GLOBAL_LOCALE)
        return wcsftime(s, maxsize, format, tp);
    return wcsftime_l(s, maxsize, format, tp, loc);
}

/* maxsize == 0 does not touch dest. The format needs a byte
 * terminator. The whole struct tm is read. %Z checks tm_zone.
 * glibc's strftime_l dereferences the locale, so
 * LC_GLOBAL_LOCALE is the plain call. */
static void filc_strftime_check(void *dl, char *s, size_t maxsize,
    void *fl, const char *format, void *tl, const struct tm *tp)
{
    filc_strlen(fl, format);
    filc_check(tl, (void *)tp, sizeof(*tp), 0);
    if (filc_fmt_uses_zone(format))
        filc_check_tm_zone(tl, tp);
    if (maxsize)
        filc_check(dl, s, maxsize, 1);
}

size_t filc_strftime(void *dl, char *s, size_t maxsize,
    void *fl, const char *format, void *tl, const struct tm *tp)
{
    filc_strftime_check(dl, s, maxsize, fl, format, tl, tp);
    return strftime(s, maxsize, format, tp);
}

size_t filc_strftime_l(void *dl, char *s, size_t maxsize,
    void *fl, const char *format, void *tl, const struct tm *tp,
    locale_t loc)
{
    filc_strftime_check(dl, s, maxsize, fl, format, tl, tp);
    if (loc == LC_GLOBAL_LOCALE)
        return strftime(s, maxsize, format, tp);
    return strftime_l(s, maxsize, format, tp, loc);
}

/* An empty format does not touch tm. Anything else may write fields
 * before failing, so the whole struct is writable. Pointers inside
 * it are not checked. A hit keeps the source capability. */
static void filc_strptime_check(void *sl, const char *s,
    void *fl, const char *format, void *tl, struct tm *tp)
{
    filc_strlen(sl, s);
    filc_strlen(fl, format);
    if (format[0])
        filc_check(tl, (void *)tp, sizeof(*tp), 1);
}

static char *filc_strptime_ret(void *sl, char *r)
{
    filc_ret_cap = r ? sl : NULL;
    return r;
}

char *filc_strptime(void *sl, const char *s, void *fl, const char *format,
    void *tl, struct tm *tp)
{
    filc_strptime_check(sl, s, fl, format, tl, tp);
    return filc_strptime_ret(sl, strptime(s, format, tp));
}

char *filc_strptime_l(void *sl, const char *s, void *fl, const char *format,
    void *tl, struct tm *tp, locale_t loc)
{
    char *r;
    filc_strptime_check(sl, s, fl, format, tl, tp);
    if (loc == LC_GLOBAL_LOCALE)
        r = strptime(s, format, tp);
    else
        r = strptime_l(s, format, tp, loc);
    return filc_strptime_ret(sl, r);
}

/* glibc writes tm_zone. Publish it so a later strlen sees a capability.
 * The bytes stay libc-owned and read-only. A null field is left alone. */
static void filc_publish_tm_zone(void *tl, struct tm *tp)
{
    const char *z;
    size_t n;
    void *zl;
    if (!tp)
        return;
    z = tp->tm_zone;
    if (!z)
        return;
    n = strlen(z);
    zl = filc_cover((void *)z, n + 1, FILC_READONLY);
    filc_store_ptr(tl, (void *)&tp->tm_zone, zl, (uintptr_t)z);
}

/* A null tm is legal only for gmtime_r. localtime_r always writes.
 * The return keeps the destination. */
static struct tm *filc_tmr_ret(void *dl, struct tm *r)
{
    filc_ret_cap = r ? dl : NULL;
    return r;
}

struct tm *filc_gmtime_r(void *tl, const time_t *timer, void *dl, struct tm *tp)
{
    struct tm *r;
    filc_check(tl, (void *)timer, sizeof(*timer), 0);
    if (tp)
        filc_check(dl, (void *)tp, sizeof(*tp), 1);
    r = gmtime_r(timer, tp);
    if (r)
        filc_publish_tm_zone(dl, tp);
    return filc_tmr_ret(dl, r);
}

struct tm *filc_localtime_r(void *tl, const time_t *timer, void *dl,
    struct tm *tp)
{
    struct tm *r;
    filc_check(tl, (void *)timer, sizeof(*timer), 0);
    filc_check(dl, (void *)tp, sizeof(*tp), 1);
    r = localtime_r(timer, tp);
    if (r)
        filc_publish_tm_zone(dl, tp);
    return filc_tmr_ret(dl, r);
}

/* "Day Mon dd hh:mm:ss yyyy\n" plus a NUL is 26 bytes. A year that
 * does not fit still touches those bytes and returns null. */
static char *filc_asc_ret(void *dl, char *r)
{
    filc_ret_cap = r ? dl : NULL;
    return r;
}

char *filc_asctime_r(void *tl, const struct tm *tp, void *dl, char *buf)
{
    filc_check(tl, (void *)tp, sizeof(*tp), 0);
    filc_check(dl, buf, 26, 1);
    return filc_asc_ret(dl, asctime_r(tp, buf));
}

char *filc_ctime_r(void *tl, const time_t *timer, void *dl, char *buf)
{
    filc_check(tl, (void *)timer, sizeof(*timer), 0);
    filc_check(dl, buf, 26, 1);
    return filc_asc_ret(dl, ctime_r(timer, buf));
}

/* The two calls share one static struct. A second cover finds that
 * same payload and does not shrink it or clear writable. */
static struct tm *filc_libc_tm(struct tm *r)
{
    if (!r) {
        filc_ret_cap = NULL;
        return NULL;
    }
    filc_cover(r, sizeof(*r), 0);
    filc_publish_tm_zone(r, r);
    filc_ret_cap = r;
    return r;
}

static char *filc_libc_str(char *s);

struct tm *filc_gmtime(void *tl, const time_t *timer)
{
    filc_check(tl, (void *)timer, sizeof(*timer), 0);
    return filc_libc_tm(gmtime(timer));
}

struct tm *filc_localtime(void *tl, const time_t *timer)
{
    filc_check(tl, (void *)timer, sizeof(*timer), 0);
    return filc_libc_tm(localtime(timer));
}

/* A null struct is legal and returns null. A year that does not fit
 * can return a string longer than 26 bytes. */
char *filc_asctime(void *tl, const struct tm *tp)
{
    if (tp)
        filc_check(tl, (void *)tp, sizeof(*tp), 0);
    return filc_libc_str(asctime(tp));
}

char *filc_ctime(void *tl, const time_t *timer)
{
    filc_check(tl, (void *)timer, sizeof(*timer), 0);
    return filc_libc_str(ctime(timer));
}

/* timelocal is the same libc function. The call may normalize fields
 * and store tm_gmtoff. On success, a non-null tm_zone is published. */
time_t filc_mktime(void *tl, struct tm *tp)
{
    time_t r;
    filc_check(tl, tp, sizeof(*tp), 1);
    r = mktime(tp);
    if (r != (time_t)-1)
        filc_publish_tm_zone(tl, tp);
    return r;
}

/* A null pointer does not write. */
time_t filc_time(void *tl, time_t *timer)
{
    if (timer)
        filc_check(tl, timer, sizeof(*timer), 1);
    return time(timer);
}

/* UTC mktime. On success, a non-null tm_zone is published. */
time_t filc_timegm(void *tl, struct tm *tp)
{
    time_t r;
    filc_check(tl, tp, sizeof(*tp), 1);
    r = timegm(tp);
    if (r != (time_t)-1)
        filc_publish_tm_zone(tl, tp);
    return r;
}

