/* Included by filc_rt.c. Checked scanf for -filc. Unbounded %s, scansets,
 * and wide %m write only inside the destination and panic on overflow. */

#define FILC_SIN_STR 0
#define FILC_SIN_FILE 1
#define FILC_SIN_WSTR 2
#define FILC_SIN_WFILE 3

static __thread int filc_sin_kind;
static __thread const char *filc_sin_s;
static __thread void *filc_sin_scap;
static __thread const wchar_t *filc_sin_ws;
static __thread void *filc_sin_wcap;
static __thread FILE *filc_sin_fp;
static __thread int filc_sin_nread;
static __thread int filc_sin_eof;
static __thread int filc_sin_ubuf[512];
static __thread int filc_sin_nu;
static __thread int filc_scan_mode;
static __thread va_list *filc_scan_ap;
static __thread int filc_scan_cap_i;
static __thread void *filc_scan_save;
static __thread int filc_scan_ai;

void filc_scan_from_str(void *cap, const char *s)
{
    filc_sin_kind = FILC_SIN_STR;
    filc_sin_s = s;
    filc_sin_scap = cap;
    filc_sin_ws = NULL;
    filc_sin_wcap = NULL;
    filc_sin_fp = NULL;
    filc_sin_nread = 0;
    filc_sin_eof = 0;
    filc_sin_nu = 0;
}

void filc_scan_from_wstr(void *cap, const wchar_t *s)
{
    filc_sin_kind = FILC_SIN_WSTR;
    filc_sin_ws = s;
    filc_sin_wcap = cap;
    filc_sin_s = NULL;
    filc_sin_scap = NULL;
    filc_sin_fp = NULL;
    filc_sin_nread = 0;
    filc_sin_eof = 0;
    filc_sin_nu = 0;
}

void filc_scan_from_file(FILE *fp, int wide)
{
    filc_sin_kind = wide ? FILC_SIN_WFILE : FILC_SIN_FILE;
    filc_sin_fp = fp ? fp : stdin;
    filc_sin_s = NULL;
    filc_sin_scap = NULL;
    filc_sin_ws = NULL;
    filc_sin_wcap = NULL;
    filc_sin_nread = 0;
    filc_sin_eof = 0;
    filc_sin_nu = 0;
}

static int filc_scan_space(int c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\v'
        || c == '\f' || c == '\r';
}

static int filc_sin_get(void)
{
    int c;

    if (filc_sin_nu) {
        filc_sin_nread++;
        return filc_sin_ubuf[--filc_sin_nu];
    }
    if (filc_sin_kind == FILC_SIN_STR) {
        if (!filc_sin_s) {
            filc_sin_eof = 1;
            return -1;
        }
        filc_check(filc_sin_scap, (void *)filc_sin_s, 1, 0);
        c = (unsigned char)*filc_sin_s;
        if (c == 0) {
            filc_sin_eof = 1;
            return -1;
        }
        filc_sin_s++;
    } else if (filc_sin_kind == FILC_SIN_WSTR) {
        if (!filc_sin_ws) {
            filc_sin_eof = 1;
            return -1;
        }
        filc_check(filc_sin_wcap, (void *)filc_sin_ws, sizeof(wchar_t), 0);
        if (*filc_sin_ws == 0) {
            filc_sin_eof = 1;
            return -1;
        }
        c = (int)*filc_sin_ws;
        filc_sin_ws++;
    } else if (filc_sin_kind == FILC_SIN_WFILE) {
        wint_t w = fgetwc(filc_sin_fp);
        if (w == WEOF) {
            filc_sin_eof = 1;
            return -1;
        }
        c = (int)w;
    } else {
        c = fgetc(filc_sin_fp);
        if (c == EOF) {
            filc_sin_eof = 1;
            return -1;
        }
    }
    filc_sin_nread++;
    return c;
}

static void filc_sin_unget(int c)
{
    if (c < 0)
        return;
    if (filc_sin_nu >= (int)(sizeof filc_sin_ubuf / sizeof filc_sin_ubuf[0]))
        filc_panic("out of bounds");
    filc_sin_ubuf[filc_sin_nu++] = c;
    if (filc_sin_nread)
        filc_sin_nread--;
    filc_sin_eof = 0;
}

/* File reads stay in this scan until it returns. Push leftover
 * characters back so the next stdio call sees them. */
static void filc_sin_flush(void)
{
    while (filc_sin_nu) {
        int c = filc_sin_ubuf[--filc_sin_nu];
        if (filc_sin_kind == FILC_SIN_FILE)
            ungetc(c, filc_sin_fp);
        else if (filc_sin_kind == FILC_SIN_WFILE)
            ungetwc((wint_t)c, filc_sin_fp);
    }
}

static void filc_sin_skip_space(void)
{
    int c;
    for (;;) {
        c = filc_sin_get();
        if (c < 0)
            return;
        if (!filc_scan_space(c)) {
            filc_sin_unget(c);
            return;
        }
    }
}

static void filc_scan_dest(int idx, int pos, void **cap, void **p)
{
    struct filc_va_sim base;
    signed char cls[FILC_FMT_MAX];
    int depth, from, i;

    if (!pos) {
        if (filc_scan_mode == 0) {
            i = filc_fmt_take(&filc_scan_ai);
            if (!filc_fmt_isptr[i])
                filc_panic("out of bounds");
            *p = filc_fmt_arg[i];
            *cap = filc_fmt_cap[i];
            return;
        }
        *p = filc_scan_arg(filc_scan_ap, (void *)*filc_scan_ap);
        if (filc_scan_mode == 1) {
            *cap = filc_call_get(filc_scan_cap_i);
            filc_scan_cap_i++;
        } else {
            *cap = filc_take_save(filc_scan_save);
        }
        return;
    }
    if (filc_scan_mode == 0) {
        if (idx < 0 || idx >= filc_fmt_n || !filc_fmt_isptr[idx])
            filc_panic("out of bounds");
        *p = filc_fmt_arg[idx];
        *cap = filc_fmt_cap[idx];
        return;
    }
    for (i = 0; i < FILC_FMT_MAX; i++)
        cls[i] = 0;
    filc_va_sim_load(&base, filc_scan_ap);
    depth = filc_fmt_va_frame(filc_scan_mode, filc_scan_cap_i,
        filc_scan_save, &from);
    *p = filc_va_slot_ptr(filc_va_arg_slot(&base, cls, idx));
    *cap = filc_fmt_cap_hold(depth, from, *p);
}

static void filc_scan_store_int(void *cap, void *p, int len, unsigned long long v,
    int signed_conv)
{
    size_t sz = filc_scan_int_size(len);
    filc_check(cap, p, sz, 1);
    if (sz == 1) {
        if (signed_conv)
            *(signed char *)p = (signed char)v;
        else
            *(unsigned char *)p = (unsigned char)v;
    } else if (sz == 2) {
        if (signed_conv)
            *(short *)p = (short)v;
        else
            *(unsigned short *)p = (unsigned short)v;
    } else if (sz == 8) {
        *(unsigned long long *)p = v;
    } else if (len == 3 || len == 5) {
        *(unsigned long *)p = (unsigned long)v;
    } else {
        *(unsigned int *)p = (unsigned int)v;
    }
}

static int filc_scan_digit(int c, int base)
{
    int d;
    if (c >= '0' && c <= '9')
        d = c - '0';
    else if (c >= 'a' && c <= 'z')
        d = c - 'a' + 10;
    else if (c >= 'A' && c <= 'Z')
        d = c - 'A' + 10;
    else
        return -1;
    if (d >= base)
        return -1;
    return d;
}

static int filc_scan_read_int(char spec, int len, long width, void *cap, void *p,
    int suppress)
{
    int c, base, sign, any, d;
    unsigned long long v;
    long used;

    if (spec != 'c' && spec != 'C')
        filc_sin_skip_space();
    c = filc_sin_get();
    if (c < 0)
        return 0;
    sign = 1;
    any = 0;
    v = 0;
    used = 0;
    if (spec == 'p') {
        if (c == '0') {
            int n = filc_sin_get();
            used++;
            if (n == 'x' || n == 'X') {
                c = filc_sin_get();
                used++;
            } else {
                filc_sin_unget(n);
                c = '0';
            }
        }
        base = 16;
    } else {
        if (c == '+' || c == '-') {
            if (c == '-')
                sign = -1;
            used++;
            if (width > 0 && used >= width) {
                return 0;
            }
            c = filc_sin_get();
        }
        if (spec == 'i' || spec == 'p')
            base = 0;
        else if (spec == 'o')
            base = 8;
        else if (spec == 'x' || spec == 'X')
            base = 16;
        else
            base = 10;
        if (base == 0 || base == 16) {
            if (c == '0') {
                int n;
                used++;
                any = 1;
                n = filc_sin_get();
                if ((n == 'x' || n == 'X')
                    && (width < 0 || used < width)) {
                    int h;
                    /* glibc consumes the x even when no hex digit follows. */
                    base = 16;
                    used++;
                    h = filc_sin_get();
                    if (filc_scan_digit(h, 16) >= 0) {
                        c = h;
                    } else {
                        filc_sin_unget(h);
                        c = -2;
                    }
                } else {
                    filc_sin_unget(n);
                    if (base == 0)
                        base = 8;
                    c = filc_sin_get();
                }
            } else if (base == 0) {
                base = 10;
            }
        }
    }
    while (c != -2 && c >= 0 && (width < 0 || used < width)) {
        d = filc_scan_digit(c, base ? base : 10);
        if (d < 0)
            break;
        any = 1;
        v = v * (unsigned)(base ? base : 10) + (unsigned)d;
        used++;
        c = filc_sin_get();
    }
    if (c != -2)
        filc_sin_unget(c);
    if (!any)
        return 0;
    if (suppress)
        return 1;
    if (spec == 'p') {
        void *pv = (void *)(uintptr_t)v;
        filc_check(cap, p, sizeof(void *), 1);
        memcpy(p, &pv, sizeof pv);
        return 1;
    }
    if (sign < 0)
        v = 0 - v;
    filc_scan_store_int(cap, p, len, v, spec == 'd' || spec == 'i');
    return 1;
}

static int filc_scan_float_char(int c)
{
    return (c >= '0' && c <= '9') || c == '+' || c == '-' || c == '.'
        || c == 'e' || c == 'E' || c == 'p' || c == 'P'
        || c == 'x' || c == 'X'
        || c == 'i' || c == 'I' || c == 'n' || c == 'N'
        || c == 'a' || c == 'A' || c == 'f' || c == 'F'
        || c == 't' || c == 'y';
}

static int filc_scan_read_float(int len, long width, void *cap, void *p,
    int suppress)
{
    char buf[512];
    int c, n;
    long used;
    char *end;
    long double v;

    filc_sin_skip_space();
    n = 0;
    used = 0;
    for (;;) {
        c = filc_sin_get();
        if (c < 0)
            break;
        if (width > 0 && used >= width) {
            filc_sin_unget(c);
            break;
        }
        if (!filc_scan_float_char(c) || n >= (int)sizeof buf - 1) {
            filc_sin_unget(c);
            break;
        }
        buf[n++] = (char)c;
        used++;
    }
    buf[n] = 0;
    if (n == 0)
        return 0;
    v = strtold(buf, &end);
    if (end == buf)
        return 0;
    while (end < buf + n) {
        /* strtold stopped early. Put the rest back. */
        n--;
        filc_sin_unget((unsigned char)buf[n]);
    }
    if (suppress)
        return 1;
    if (len == 6) {
        filc_check(cap, p, sizeof(long double), 1);
        *(long double *)p = v;
    } else if (len == 3 || len == 4) {
        filc_check(cap, p, sizeof(double), 1);
        *(double *)p = (double)v;
    } else {
        filc_check(cap, p, sizeof(float), 1);
        *(float *)p = (float)v;
    }
    return 1;
}

static int filc_scan_set_has(const char *set, int invert, int c)
{
    const unsigned char *s = (const unsigned char *)set;
    int hit = 0;
    if (*s == ']') {
        if (c == ']')
            hit = 1;
        s++;
    }
    while (*s && *s != ']') {
        if (s[1] == '-' && s[2] && s[2] != ']') {
            if (c >= s[0] && c <= s[2])
                hit = 1;
            s += 3;
        } else {
            if (c == *s)
                hit = 1;
            s++;
        }
    }
    return invert ? !hit : hit;
}

static int filc_scan_wide_dest(char spec, int len, int wfmt)
{
    if (spec == 'S' || spec == 'C')
        return 1;
    if (len == 3 && (spec == 's' || spec == 'c' || spec == '['))
        return 1;
    return 0;
}

static int filc_scan_read_chars(char spec, int len, long width, const char *set,
    int invert, void *cap, void *p, int suppress, int alloc, int wfmt)
{
    int wide_dst, wide_src, c, n, maxn, i;
    int need_nul;
    size_t elem;
    char *bytes;
    wchar_t *wides;
    void *tmp;
    size_t bytesz;

    wide_dst = filc_scan_wide_dest(spec, len, wfmt);
    wide_src = (filc_sin_kind == FILC_SIN_WSTR || filc_sin_kind == FILC_SIN_WFILE);
    need_nul = (spec == 's' || spec == 'S' || spec == '[');
    if (spec == 's' || spec == 'S')
        filc_sin_skip_space();
    if (spec != 'c' && spec != 'C' && width == 0)
        width = -1;
    maxn = (width > 0) ? (int)width : -1;
    if (spec == 'c' || spec == 'C') {
        if (maxn < 0)
            maxn = 1;
        need_nul = 0;
    }
    n = 0;
    bytes = NULL;
    wides = NULL;
    tmp = NULL;
    elem = wide_dst ? sizeof(wchar_t) : 1;
    if (alloc) {
        bytesz = 16 * elem;
        tmp = filc_malloc(bytesz);
        if (!tmp)
            filc_panic("out of memory");
        if (wide_dst)
            wides = (wchar_t *)tmp;
        else
            bytes = (char *)tmp;
    } else if (!suppress) {
        if (wide_dst)
            wides = (wchar_t *)p;
        else
            bytes = (char *)p;
    }
    for (;;) {
        wchar_t wc;
        char mb[MB_LEN_MAX];
        int mbn;
        if (maxn >= 0 && n >= maxn)
            break;
        c = filc_sin_get();
        if (c < 0)
            break;
        if (spec == 's' || spec == 'S') {
            if (filc_scan_space(c)) {
                filc_sin_unget(c);
                break;
            }
        } else if (spec == '[') {
            int mc = c;
            if (wide_src && !wide_dst)
                mc = (c > 0 && c < 256) ? c : 0;
            if (!filc_scan_set_has(set, invert, mc)) {
                filc_sin_unget(c);
                break;
            }
        }
        if (!alloc && !suppress) {
            size_t have = filc_writable_tail(cap, p);
            size_t want = (size_t)(n + 1 + (need_nul ? 1 : 0)) * elem;
            if (want > have)
                filc_panic("out of bounds");
        }
        if (alloc && (size_t)(n + 1 + (need_nul ? 1 : 0)) * elem > bytesz) {
            void *nt;
            bytesz *= 2;
            nt = filc_malloc(bytesz);
            if (!nt)
                filc_panic("out of memory");
            memcpy(nt, tmp, (size_t)n * elem);
            tmp = nt;
            if (wide_dst)
                wides = (wchar_t *)tmp;
            else
                bytes = (char *)tmp;
        }
        if (wide_dst) {
            if (wide_src) {
                wc = (wchar_t)c;
            } else {
                mbstate_t st;
                memset(&st, 0, sizeof st);
                mb[0] = (char)c;
                mbn = (int)mbrtowc(&wc, mb, 1, &st);
                if (mbn < 0)
                    wc = (wchar_t)(unsigned char)c;
            }
            if (!suppress)
                wides[n] = wc;
        } else {
            if (wide_src) {
                mbstate_t st;
                memset(&st, 0, sizeof st);
                mbn = (int)wcrtomb(mb, (wchar_t)c, &st);
                if (mbn <= 0) {
                    mb[0] = (char)c;
                    mbn = 1;
                }
                if (!suppress) {
                    if (!alloc) {
                        size_t have = filc_writable_tail(cap, p);
                        if ((size_t)n + (size_t)mbn + (need_nul ? 1 : 0) > have)
                            filc_panic("out of bounds");
                    }
                    for (i = 0; i < mbn; i++)
                        bytes[n + i] = mb[i];
                }
                n += mbn;
                continue;
            }
            if (!suppress)
                bytes[n] = (char)c;
        }
        n++;
    }
    if (n == 0)
        return 0;
    if (suppress)
        return 1;
    if (need_nul) {
        if (!alloc) {
            size_t have = filc_writable_tail(cap, p);
            if ((size_t)(n + 1) * elem > have)
                filc_panic("out of bounds");
        }
        if (wide_dst)
            wides[n] = 0;
        else
            bytes[n] = 0;
    }
    if (alloc) {
        void *slot_cap = cap;
        void **slot = (void **)p;
        size_t outn = (size_t)n * elem + (need_nul ? elem : 0);
        void *out = filc_malloc(outn);
        if (!out)
            filc_panic("out of memory");
        memcpy(out, tmp, outn);
        filc_check(slot_cap, slot, sizeof(void *), 1);
        filc_store_ptr(slot_cap, slot, out, (uintptr_t)out);
    } else if (wide_dst) {
        filc_check(cap, p, (size_t)(n + (need_nul ? 1 : 0)) * elem, 1);
    } else {
        filc_check(cap, p, (size_t)n + (need_nul ? 1 : 0), 1);
    }
    (void)len;
    return 1;
}

static int filc_scan_one_conv(const char **pfmt, const wchar_t **pwfmt, int wfmt,
    int assigned)
{
    int data, data_set, suppress, alloc, len, invert;
    long width;
    char spec;
    const char *set;
    char setbuf[256];
    void *cap, *p;
    int ok;
    int i;

    data = -1;
    data_set = 0;
    suppress = 0;
    alloc = 0;
    invert = 0;
    width = -1;
    cap = NULL;
    p = NULL;
    set = NULL;
    if (wfmt) {
        const wchar_t *s = *pwfmt;
        if (*s >= L'1' && *s <= L'9') {
            const char *tmp;
            char nb[16];
            int k = 0;
            while (s[k] >= L'0' && s[k] <= L'9' && k < 15) {
                nb[k] = (char)s[k];
                k++;
            }
            nb[k] = 0;
            tmp = nb;
            if (s[k] == L'$' && filc_fmt_dollar(&tmp, &data)) {
                data_set = 1;
                s += k + 1;
            }
        }
        if (*s == L'*') {
            suppress = 1;
            s++;
        }
        if (*s == L'm') {
            alloc = 1;
            s++;
        }
        if (*s >= L'0' && *s <= L'9') {
            width = 0;
            while (*s >= L'0' && *s <= L'9') {
                width = width * 10 + (long)(*s - L'0');
                s++;
            }
        }
        if (*s == L'm') {
            alloc = 1;
            s++;
        }
        {
            char tmp[8];
            const char *tp;
            int k = 0;
            while ((*s == L'h' || *s == L'l' || *s == L'L' || *s == L'z'
                    || *s == L't' || *s == L'j' || *s == L'q') && k < 7) {
                tmp[k++] = (char)*s;
                s++;
            }
            tmp[k] = 0;
            tp = tmp;
            len = filc_scan_len(&tp);
        }
        spec = (char)*s;
        if (!spec)
            filc_panic("out of bounds");
        s++;
        if (spec == '[') {
            int n = 0;
            if (*s == L'^') {
                invert = 1;
                s++;
            }
            if (*s == L']')
                setbuf[n++] = ']';
            if (*s == L']')
                s++;
            while (*s && *s != L']' && n < 254)
                setbuf[n++] = (char)*s++;
            setbuf[n] = 0;
            if (*s == L']')
                s++;
            set = setbuf;
        }
        *pwfmt = s;
    } else {
        const char *s = *pfmt;
        data_set = filc_fmt_dollar(&s, &data);
        if (*s == '*') {
            suppress = 1;
            s++;
        }
        if (filc_scan_take_m(&s))
            alloc = 1;
        if (*s >= '0' && *s <= '9') {
            width = 0;
            while (*s >= '0' && *s <= '9') {
                width = width * 10 + (long)(*s - '0');
                s++;
            }
        }
        if (filc_scan_take_m(&s))
            alloc = 1;
        len = filc_scan_len(&s);
        spec = *s;
        if (!spec)
            filc_panic("out of bounds");
        s++;
        if (spec == '[') {
            int n = 0;
            if (*s == '^') {
                invert = 1;
                s++;
            }
            if (*s == ']')
                setbuf[n++] = ']';
            if (*s == ']')
                s++;
            while (*s && *s != ']' && n < 254)
                setbuf[n++] = *s++;
            setbuf[n] = 0;
            if (*s == ']')
                s++;
            set = setbuf;
        }
        *pfmt = s;
    }
    if (spec == '%') {
        int c = filc_sin_get();
        if (c != '%') {
            filc_sin_unget(c);
            return -1;
        }
        return assigned;
    }
    if (alloc && (suppress
            || (spec != 's' && spec != 'c' && spec != '['
                && spec != 'S' && spec != 'C')))
        filc_panic("unchecked sscanf");
    if (!suppress)
        filc_scan_dest(data, data_set, &cap, &p);
    ok = 0;
    if (spec == 'n') {
        if (!suppress)
            filc_scan_store_int(cap, p, len, (unsigned long long)filc_sin_nread, 1);
        return assigned;
    }
    if (spec == 'd' || spec == 'i' || spec == 'u' || spec == 'o'
        || spec == 'x' || spec == 'X' || spec == 'p') {
        ok = filc_scan_read_int(spec, len, width, cap, p, suppress);
    } else if (spec == 'a' || spec == 'A' || spec == 'e' || spec == 'E'
        || spec == 'f' || spec == 'F' || spec == 'g' || spec == 'G') {
        ok = filc_scan_read_float(len, width, cap, p, suppress);
    } else if (spec == 'c' || spec == 'C' || spec == 's' || spec == 'S'
        || spec == '[') {
        ok = filc_scan_read_chars(spec, len, width, set, invert, cap, p,
            suppress, alloc, wfmt);
    } else {
        filc_panic("unchecked sscanf");
    }
    (void)i;
    if (!ok) {
        if (alloc && p) {
            filc_check(cap, p, sizeof(void *), 1);
            filc_store_ptr(cap, p, NULL, 0);
        }
        return -1;
    }
    if (!suppress && spec != 'n')
        assigned++;
    return assigned;
}

static int filc_scan_run(void)
{
    const char *fmt = filc_fmt_s;
    const wchar_t *wfmt = filc_scan_wfmt;
    int assigned = 0;
    int w = wfmt != NULL;
    int start_eof;

    start_eof = 0;
    if (!fmt && !wfmt) {
        filc_sin_flush();
        filc_fmt_drop();
        return 0;
    }
    filc_scan_ai = 0;
    while (w ? (*wfmt != 0) : (*fmt != 0)) {
        if (w ? filc_scan_space((int)*wfmt) : filc_scan_space((unsigned char)*fmt)) {
            filc_sin_skip_space();
            while (w ? filc_scan_space((int)*wfmt)
                     : (*fmt && filc_scan_space((unsigned char)*fmt))) {
                if (w)
                    wfmt++;
                else
                    fmt++;
            }
            continue;
        }
        if ((w && *wfmt == L'%') || (!w && *fmt == '%')) {
            int next;
            if (w)
                wfmt++;
            else
                fmt++;
            next = filc_scan_one_conv(&fmt, &wfmt, w, assigned);
            if (next < 0) {
                if (assigned == 0 && filc_sin_eof)
                    assigned = -1;
                break;
            }
            assigned = next;
            continue;
        }
        {
            int c = filc_sin_get();
            int lit = w ? (int)*wfmt : (unsigned char)*fmt;
            if (c != lit) {
                filc_sin_unget(c);
                if (assigned == 0 && filc_sin_eof)
                    assigned = -1;
                break;
            }
            if (w)
                wfmt++;
            else
                fmt++;
        }
    }
    (void)start_eof;
    filc_sin_flush();
    filc_fmt_drop();
    return assigned;
}

int filc_scan_exec(void)
{
    filc_scan_mode = 0;
    filc_scan_ap = NULL;
    filc_scan_cap_i = 0;
    filc_scan_save = NULL;
    return filc_scan_run();
}

int filc_scan_vexec(void *al, va_list ap)
{
    va_list aq;
    void *save;
    int r;
    filc_check(al, ap, sizeof(va_list), 1);
#if defined(__x86_64__)
    save = *(void **)((char *)ap + 16);
#else
    (void)save;
    filc_panic("unchecked sscanf");
#endif
    if (filc_scan_va_depth0 >= 0 && filc_scan_va_depth0 < call_depth)
        call_va_idx[filc_scan_va_depth0] = filc_scan_va_idx0;
    va_copy(aq, ap);
    filc_cover((void *)aq, sizeof(va_list), 0);
    filc_scan_mode = 2;
    filc_scan_ap = &aq;
    filc_scan_cap_i = 0;
    filc_scan_save = save;
    r = filc_scan_run();
    filc_uncover((void *)aq);
    va_end(aq);
    return r;
}

int filc_scan_iexec(va_list ap, int cap_i)
{
    va_list aq;
    int r;
    va_copy(aq, ap);
    filc_cover((void *)aq, sizeof(va_list), 0);
    filc_scan_mode = 1;
    filc_scan_ap = &aq;
    filc_scan_cap_i = cap_i;
    filc_scan_save = NULL;
    r = filc_scan_run();
    filc_uncover((void *)aq);
    va_end(aq);
    return r;
}
