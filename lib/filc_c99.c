/* filc_c99.c - freestanding C99 calls outside stdio and math.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later. One member: the zone table, the ctype table,
 * and the rand state stay together.
 *
 * Compiled with -filc and without -nostdlib, so a public libc name
 * here would be intercepted. Helpers stay static or live in filc_rt.
 */
#include <stdarg.h>

extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);
extern int *__errno_location(void);
extern void *filc_malloc(unsigned long n);
extern void *filc_aligned_alloc(unsigned long align, unsigned long size);
extern void *filc_memalign(unsigned long align, unsigned long size);
extern void filc_free(void *lower, void *ptr);
extern char *filc_env_lookup(const char *name);
extern char **filc_env_block(void);
extern int filc_env_set(const char *name, const char *value, int overwrite);
extern int filc_env_put(char *string);
extern int filc_env_unset(const char *name);
extern int filc_env_is_secure(void);
extern unsigned long filc_page_size(void);
extern int filc_aux_has(unsigned long type);
extern unsigned long filc_aux_get(unsigned long type);
extern void filc_set_ret(void *lower);
extern void filc_panic(const char *msg);
extern void *filc_map_publish(void *p, unsigned long length, int prot);
extern int filc_unmap_map(void *addr, unsigned long length);
extern int filc_protect_map(void *addr, unsigned long length, int prot);
extern int filc_atexit_add(void (*fn)(void));
extern void filc_check_func(void *lower, void *ptr);
extern int filc_raw_setjmp(void *env);
extern void filc_raw_longjmp(void *env, int val);
extern void filc_jmp_save(void *env);
extern void filc_jmp_restore(void *env);
extern void filc_sig_restore(void);
extern int filc_sig_action(int sig, const void *act, void *old);
extern void filc_note_signal(int sig, void *handler);
extern void filc_prog_copy(char *dst, int n);

struct filc_tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
    long tm_gmtoff;
    const char *tm_zone;
};

typedef char filc_tm_size_ok[(sizeof(struct filc_tm) == 56) ? 1 : -1];

struct filc_wf {
    int fd;
    int flags;
    int ungot;
};

static int filc_err(void)
{
    return *__errno_location();
}

static void filc_seterr(int e)
{
    *__errno_location() = e;
}

int abs(int x)
{
    unsigned u = (unsigned)x;

    if (x < 0)
        u = 0u - u;
    return (int)u;
}

long labs(long x)
{
    unsigned long u = (unsigned long)x;

    if (x < 0)
        u = 0ul - u;
    return (long)u;
}

long long llabs(long long x)
{
    unsigned long long u = (unsigned long long)x;

    if (x < 0)
        u = 0ull - u;
    return (long long)u;
}

long long imaxabs(long long x)
{
    unsigned long long u = (unsigned long long)x;

    if (x < 0)
        u = 0ull - u;
    return (long long)u;
}

typedef struct { int quot; int rem; } filc_div_t;
typedef struct { long quot; long rem; } filc_ldiv_t;
typedef struct { long long quot; long long rem; } filc_lldiv_t;

filc_div_t div(int n, int d)
{
    filc_div_t r;

    r.quot = n / d;
    r.rem = n % d;
    return r;
}

filc_ldiv_t ldiv(long n, long d)
{
    filc_ldiv_t r;

    r.quot = n / d;
    r.rem = n % d;
    return r;
}

filc_lldiv_t lldiv(long long n, long long d)
{
    filc_lldiv_t r;

    r.quot = n / d;
    r.rem = n % d;
    return r;
}

filc_lldiv_t imaxdiv(long long n, long long d)
{
    filc_lldiv_t r;

    r.quot = n / d;
    r.rem = n % d;
    return r;
}

static unsigned filc_rand_state[31];
static int filc_rand_f, filc_rand_r, filc_rand_ready;

static int filc_rand_one(void)
{
    unsigned val = filc_rand_state[filc_rand_f] + filc_rand_state[filc_rand_r];
    int result = (int)(val >> 1);

    filc_rand_state[filc_rand_f] = val;
    filc_rand_f++;
    if (filc_rand_f >= 31) {
        filc_rand_f = 0;
        filc_rand_r++;
    } else {
        filc_rand_r++;
        if (filc_rand_r >= 31)
            filc_rand_r = 0;
    }
    return result;
}

static void filc_srand(unsigned seed)
{
    int i, word, kc;

    if (seed == 0)
        seed = 1;
    filc_rand_state[0] = seed;
    word = (int)seed;
    for (i = 1; i < 31; i++) {
        int hi = word / 127773;
        int lo = word % 127773;

        word = 16807 * lo - 2836 * hi;
        if (word < 0)
            word += 2147483647;
        filc_rand_state[i] = (unsigned)word;
    }
    filc_rand_f = 3;
    filc_rand_r = 0;
    kc = 310;
    while (--kc >= 0)
        (void)filc_rand_one();
    filc_rand_ready = 1;
}

void srand(unsigned seed)
{
    filc_srand(seed);
}

int rand(void)
{
    if (!filc_rand_ready)
        filc_srand(1);
    return filc_rand_one();
}

int atexit(void (*fn)(void))
{
    if (!fn)
        return -1;
    filc_check_func(fn, fn);
    return filc_atexit_add(fn);
}

void _Exit(int code)
{
    filc_syscall(231, code, 0, 0, 0, 0, 0);
    for (;;)
        ;
}

char *getenv(const char *name)
{
    const char *p;

    p = name;
    (void)*p;
    while (*p)
        p++;
    return filc_env_lookup(name);
}

static void filc_env_walk(const char *s)
{
    const char *p;

    p = s;
    (void)*p;
    while (*p)
        p++;
}

int setenv(const char *name, const char *value, int overwrite)
{
    filc_env_walk(name);
    filc_env_walk(value);
    return filc_env_set(name, value, overwrite);
}

int putenv(char *string)
{
    filc_env_walk(string);
    return filc_env_put(string);
}

int unsetenv(const char *name)
{
    filc_env_walk(name);
    return filc_env_unset(name);
}

char *secure_getenv(const char *name)
{
    filc_env_walk(name);
    if (filc_env_is_secure()) {
        filc_set_ret(0);
        return 0;
    }
    return filc_env_lookup(name);
}

static void filc_swap(unsigned char *a, unsigned char *b, unsigned long n)
{
    unsigned long i;

    for (i = 0; i < n; i++) {
        unsigned char t = a[i];

        a[i] = b[i];
        b[i] = t;
    }
}

static void filc_qsift(unsigned char *base, unsigned long size, unsigned long n,
    unsigned long i, int (*cmp)(const void *, const void *))
{
    for (;;) {
        unsigned long l = i * 2 + 1;
        unsigned long r = l + 1;
        unsigned long m = i;

        if (l < n && cmp(base + l * size, base + m * size) > 0)
            m = l;
        if (r < n && cmp(base + r * size, base + m * size) > 0)
            m = r;
        if (m == i)
            break;
        filc_swap(base + i * size, base + m * size, size);
        i = m;
    }
}

void qsort(void *base, unsigned long nmemb, unsigned long size,
    int (*cmp)(const void *, const void *))
{
    unsigned char *b = base;
    unsigned long i;

    if (!nmemb || !size)
        return;
    (void)b[0];
    (void)b[nmemb * size - 1];
    filc_check_func(cmp, cmp);
    if (nmemb < 2)
        return;
    for (i = nmemb / 2; i > 0; i--)
        filc_qsift(b, size, nmemb, i - 1, cmp);
    for (i = nmemb - 1; i > 0; i--) {
        filc_swap(b, b + i * size, size);
        filc_qsift(b, size, i, 0, cmp);
    }
}

/* glibc order: the extra pointer is the comparator's last argument. */
static void filc_qsift_r(unsigned char *base, unsigned long size,
    unsigned long n, unsigned long i,
    int (*cmp)(const void *, const void *, void *), void *arg)
{
    for (;;) {
        unsigned long l = i * 2 + 1;
        unsigned long r = l + 1;
        unsigned long m = i;

        if (l < n && cmp(base + l * size, base + m * size, arg) > 0)
            m = l;
        if (r < n && cmp(base + r * size, base + m * size, arg) > 0)
            m = r;
        if (m == i)
            break;
        filc_swap(base + i * size, base + m * size, size);
        i = m;
    }
}

void qsort_r(void *base, unsigned long nmemb, unsigned long size,
    int (*cmp)(const void *, const void *, void *), void *arg)
{
    unsigned char *b = base;
    unsigned long i;

    if (!nmemb || !size)
        return;
    (void)b[0];
    (void)b[nmemb * size - 1];
    filc_check_func(cmp, cmp);
    if (nmemb < 2)
        return;
    for (i = nmemb / 2; i > 0; i--)
        filc_qsift_r(b, size, nmemb, i - 1, cmp, arg);
    for (i = nmemb - 1; i > 0; i--) {
        filc_swap(b, b + i * size, size);
        filc_qsift_r(b, size, i, 0, cmp, arg);
    }
}

void *bsearch(const void *key, const void *base, unsigned long nmemb,
    unsigned long size, int (*cmp)(const void *, const void *))
{
    const unsigned char *b = base;
    unsigned long lo = 0;
    unsigned long hi = nmemb;

    if (!nmemb || !size)
        return 0;
    (void)*(const unsigned char *)key;
    (void)b[nmemb * size - 1];
    filc_check_func(cmp, cmp);
    while (lo < hi) {
        unsigned long mid = lo + (hi - lo) / 2;
        int c = cmp(key, b + mid * size);

        if (c == 0)
            return (void *)(b + mid * size);
        if (c < 0)
            hi = mid;
        else
            lo = mid + 1;
    }
    return 0;
}

int system(const char *cmd)
{
    char *argv[4];
    char *empty[1];
    char **env;
    long pid, wr;
    int st;
    const char *p;

    if (!cmd)
        return 1;
    p = cmd;
    while (*p)
        p++;
    argv[0] = (char *)"/bin/sh";
    argv[1] = (char *)"-c";
    argv[2] = (char *)cmd;
    argv[3] = 0;
    env = filc_env_block();
    if (!env) {
        empty[0] = 0;
        env = empty;
    }
    pid = filc_syscall(57, 0, 0, 0, 0, 0, 0);
    if (pid < 0) {
        filc_seterr((int)-pid);
        return -1;
    }
    if (pid == 0) {
        filc_syscall(59, (long)"/bin/sh", (long)argv, (long)env, 0, 0, 0);
        filc_syscall(231, 127, 0, 0, 0, 0, 0);
    }
    for (;;) {
        wr = filc_syscall(61, pid, (long)&st, 0, 0, 0, 0);
        if (wr >= 0)
            return st;
        if (wr != -4) {
            filc_seterr((int)-wr);
            return -1;
        }
    }
}

static unsigned short filc_ctype_tab[384];
static const unsigned short *filc_ctype_ptr;
static int filc_ctype_ready;

static void filc_ctype_setup(void)
{
    int c;

    if (filc_ctype_ready)
        return;
    for (c = 0; c < 256; c++) {
        unsigned short b = 0;

        if (c < 32 || c == 127)
            b = (unsigned short)(b | 2);
        if (c == ' ' || c == '\t')
            b = (unsigned short)(b | 1);
        if (c == ' ' || c == '\t' || c == '\n' || c == '\v'
            || c == '\f' || c == '\r')
            b = (unsigned short)(b | 8192);
        if (c >= '0' && c <= '9')
            b = (unsigned short)(b | 2048 | 4096 | 8);
        if (c >= 'A' && c <= 'Z')
            b = (unsigned short)(b | 256 | 1024 | 8);
        if (c >= 'a' && c <= 'z')
            b = (unsigned short)(b | 512 | 1024 | 8);
        if ((c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f'))
            b = (unsigned short)(b | 4096);
        if (c >= 33 && c <= 126 && (b & 8) == 0)
            b = (unsigned short)(b | 4);
        if (b & (8 | 4))
            b = (unsigned short)(b | 32768);
        if ((b & 32768) || c == ' ')
            b = (unsigned short)(b | 16384);
        filc_ctype_tab[c + 128] = b;
    }
    filc_ctype_ptr = filc_ctype_tab + 128;
    filc_ctype_ready = 1;
}

const unsigned short **__ctype_b_loc(void)
{
    filc_ctype_setup();
    return (const unsigned short **)&filc_ctype_ptr;
}

int tolower(int c)
{
    if (c >= 'A' && c <= 'Z')
        return c + 32;
    return c;
}

int toupper(int c)
{
    if (c >= 'a' && c <= 'z')
        return c - 32;
    return c;
}

static int filc_wbits(unsigned wc)
{
    filc_ctype_setup();
    if (wc > 255)
        return 0;
    return filc_ctype_tab[wc + 128];
}

int iswalnum(unsigned wc) { return filc_wbits(wc) & 8; }
int iswalpha(unsigned wc) { return filc_wbits(wc) & 1024; }
int iswblank(unsigned wc) { return filc_wbits(wc) & 1; }
int iswcntrl(unsigned wc) { return filc_wbits(wc) & 2; }
int iswdigit(unsigned wc) { return wc <= 255 && wc >= '0' && wc <= '9'; }
int iswgraph(unsigned wc) { return filc_wbits(wc) & 32768; }
int iswlower(unsigned wc) { return filc_wbits(wc) & 512; }
int iswprint(unsigned wc) { return filc_wbits(wc) & 16384; }
int iswpunct(unsigned wc) { return filc_wbits(wc) & 4; }
int iswspace(unsigned wc) { return filc_wbits(wc) & 8192; }
int iswupper(unsigned wc) { return filc_wbits(wc) & 256; }
int iswxdigit(unsigned wc) { return filc_wbits(wc) & 4096; }

int iswalnum_l(unsigned wc, void *loc) { (void)loc; return filc_wbits(wc) & 8; }
int iswalpha_l(unsigned wc, void *loc) { (void)loc; return filc_wbits(wc) & 1024; }
int iswblank_l(unsigned wc, void *loc) { (void)loc; return filc_wbits(wc) & 1; }
int iswcntrl_l(unsigned wc, void *loc) { (void)loc; return filc_wbits(wc) & 2; }
int iswdigit_l(unsigned wc, void *loc)
{
    (void)loc;
    return wc <= 255 && wc >= '0' && wc <= '9';
}
int iswgraph_l(unsigned wc, void *loc) { (void)loc; return filc_wbits(wc) & 32768; }
int iswlower_l(unsigned wc, void *loc) { (void)loc; return filc_wbits(wc) & 512; }
int iswprint_l(unsigned wc, void *loc) { (void)loc; return filc_wbits(wc) & 16384; }
int iswpunct_l(unsigned wc, void *loc) { (void)loc; return filc_wbits(wc) & 4; }
int iswspace_l(unsigned wc, void *loc) { (void)loc; return filc_wbits(wc) & 8192; }
int iswupper_l(unsigned wc, void *loc) { (void)loc; return filc_wbits(wc) & 256; }
int iswxdigit_l(unsigned wc, void *loc) { (void)loc; return filc_wbits(wc) & 4096; }

static int filc_wname(const char *s, const char *t)
{
    while (*s && *t && *s == *t) {
        s++;
        t++;
    }
    return *s == 0 && *t == 0;
}

static int filc_nstr(const char *s);

static unsigned long filc_wctype(const char *name)
{
    static const char *names[] = {
        "alnum", "alpha", "blank", "cntrl", "digit", "graph",
        "lower", "print", "punct", "space", "upper", "xdigit"
    };
    unsigned long i;

    for (i = 0; i < 12; i++) {
        if (filc_wname(name, names[i]))
            return i + 1;
    }
    return 0;
}

unsigned long wctype(const char *name)
{
    (void)*name;
    return filc_wctype(name);
}

unsigned long wctype_l(const char *name, void *loc)
{
    (void)loc;
    if (filc_nstr(name) < 0)
        return 0;
    return filc_wctype(name);
}

static int filc_iswctype(unsigned wc, unsigned long desc)
{
    if (desc == 5)
        return wc <= 255 && wc >= '0' && wc <= '9';
    if (desc == 1) return (filc_wbits(wc) & 8) != 0;
    if (desc == 2) return (filc_wbits(wc) & 1024) != 0;
    if (desc == 3) return (filc_wbits(wc) & 1) != 0;
    if (desc == 4) return (filc_wbits(wc) & 2) != 0;
    if (desc == 6) return (filc_wbits(wc) & 32768) != 0;
    if (desc == 7) return (filc_wbits(wc) & 512) != 0;
    if (desc == 8) return (filc_wbits(wc) & 16384) != 0;
    if (desc == 9) return (filc_wbits(wc) & 4) != 0;
    if (desc == 10) return (filc_wbits(wc) & 8192) != 0;
    if (desc == 11) return (filc_wbits(wc) & 256) != 0;
    if (desc == 12) return (filc_wbits(wc) & 4096) != 0;
    return 0;
}

int iswctype(unsigned wc, unsigned long desc)
{
    return filc_iswctype(wc, desc);
}

int iswctype_l(unsigned wc, unsigned long desc, void *loc)
{
    (void)loc;
    return filc_iswctype(wc, desc);
}

static unsigned long filc_wctrans(const char *name)
{
    if (filc_wname(name, "tolower"))
        return 1;
    if (filc_wname(name, "toupper"))
        return 2;
    return 0;
}

unsigned long wctrans(const char *name)
{
    (void)*name;
    return filc_wctrans(name);
}

unsigned long wctrans_l(const char *name, void *loc)
{
    (void)loc;
    if (filc_nstr(name) < 0)
        return 0;
    return filc_wctrans(name);
}

static unsigned filc_wlower(unsigned wc)
{
    if (wc >= 'A' && wc <= 'Z')
        return wc + 32;
    return wc;
}

static unsigned filc_wupper(unsigned wc)
{
    if (wc >= 'a' && wc <= 'z')
        return wc - 32;
    return wc;
}

static unsigned filc_towctrans(unsigned wc, unsigned long desc)
{
    if (desc == 1)
        return filc_wlower(wc);
    if (desc == 2)
        return filc_wupper(wc);
    return wc;
}

unsigned towctrans(unsigned wc, unsigned long desc)
{
    return filc_towctrans(wc, desc);
}

unsigned towctrans_l(unsigned wc, unsigned long desc, void *loc)
{
    (void)loc;
    return filc_towctrans(wc, desc);
}

unsigned towlower(unsigned wc)
{
    return filc_wlower(wc);
}

unsigned towupper(unsigned wc)
{
    return filc_wupper(wc);
}

unsigned towlower_l(unsigned wc, void *loc)
{
    (void)loc;
    return filc_wlower(wc);
}

unsigned towupper_l(unsigned wc, void *loc)
{
    (void)loc;
    return filc_wupper(wc);
}

static int filc_mb;

int mblen(const char *s, unsigned long n)
{
    if (!s) {
        filc_mb = 0;
        return 0;
    }
    if (n == 0)
        return -1;
    if ((unsigned char)*s == 0)
        return 0;
    if ((unsigned char)*s >= 128) {
        filc_seterr(84);
        return -1;
    }
    return 1;
}

int mbtowc(int *wc, const char *s, unsigned long n)
{
    if (!s) {
        filc_mb = 0;
        return 0;
    }
    if (n == 0)
        return -1;
    if ((unsigned char)*s == 0) {
        if (wc)
            *wc = 0;
        return 0;
    }
    if ((unsigned char)*s >= 128) {
        filc_seterr(84);
        return -1;
    }
    if (wc)
        *wc = (unsigned char)*s;
    return 1;
}

int wctomb(char *s, int wc)
{
    if (!s)
        return 0;
    if ((unsigned)wc > 127) {
        filc_seterr(84);
        return -1;
    }
    *s = (char)wc;
    return 1;
}

unsigned long mbstowcs(int *dst, const char *s, unsigned long n)
{
    unsigned long i = 0;

    (void)*s;
    while (s[i] && i < n) {
        if ((unsigned char)s[i] >= 128) {
            filc_seterr(84);
            return (unsigned long)-1;
        }
        if (dst)
            dst[i] = (unsigned char)s[i];
        i++;
    }
    if (dst && i < n)
        dst[i] = 0;
    return i;
}

unsigned long wcstombs(char *dst, const int *s, unsigned long n)
{
    unsigned long i = 0;

    (void)*s;
    while (s[i] && i < n) {
        if ((unsigned)s[i] > 127) {
            filc_seterr(84);
            return (unsigned long)-1;
        }
        if (dst)
            dst[i] = (char)s[i];
        i++;
    }
    if (dst && i < n)
        dst[i] = 0;
    return i;
}

int mbsinit(const void *ps)
{
    const unsigned char *p = ps;
    int i;

    if (!ps)
        return 1;
    for (i = 0; i < 8; i++) {
        if (p[i])
            return 0;
    }
    return 1;
}

static void filc_mb_touch_src(const char *s, unsigned long n)
{
    unsigned long i;
    unsigned char sink = 0;

    for (i = 0; i < n; i++)
        sink |= (unsigned char)s[i];
    (void)sink;
}

unsigned long mbrtowc(int *pwc, const char *s, unsigned long n, void *ps)
{
    (void)ps;
    if (!s)
        return 0;
    /* The count is the source range, including bytes the conversion
     * does not consume. */
    filc_mb_touch_src(s, n);
    if (n == 0)
        return (unsigned long)-2;
    if ((unsigned char)*s == 0) {
        if (pwc)
            *pwc = 0;
        return 0;
    }
    if ((unsigned char)*s >= 128) {
        filc_seterr(84);
        return (unsigned long)-1;
    }
    if (pwc)
        *pwc = (unsigned char)*s;
    return 1;
}

unsigned long mbrlen(const char *s, unsigned long n, void *ps)
{
    (void)ps;
    if (!s)
        filc_panic("null capability");
    filc_mb_touch_src(s, n);
    if (n == 0)
        return (unsigned long)-2;
    if ((unsigned char)*s == 0)
        return 0;
    if ((unsigned char)*s >= 128) {
        filc_seterr(84);
        return (unsigned long)-1;
    }
    return 1;
}

unsigned long wcrtomb(char *s, int wc, void *ps)
{
    (void)ps;
    if (!s)
        return 1;
    if ((unsigned)wc > 127) {
        filc_seterr(84);
        return (unsigned long)-1;
    }
    /* C locale stores one byte. Touch that destination byte. */
    {
        char sink = *s;
        *s = sink;
    }
    *s = (char)wc;
    return 1;
}

unsigned btowc(int c)
{
    if (c < 0 || c > 127)
        return (unsigned)-1;
    return (unsigned)c;
}

int wctob(unsigned wc)
{
    if (wc > 127)
        return -1;
    return (int)wc;
}

unsigned long mbsrtowcs(int *dst, const char **src, unsigned long n, void *ps)
{
    const char *s;
    unsigned long i = 0;

    (void)ps;
    (void)*src;
    s = *src;
    while (s[i] && i < n) {
        if ((unsigned char)s[i] >= 128) {
            filc_seterr(84);
            *src = s + i;
            return (unsigned long)-1;
        }
        if (dst)
            dst[i] = (unsigned char)s[i];
        i++;
    }
    if (!s[i]) {
        if (dst && i < n)
            dst[i] = 0;
        *src = 0;
    } else if (dst) {
        *src = s + i;
    }
    return i;
}

unsigned long wcsrtombs(char *dst, const int **src, unsigned long n, void *ps)
{
    const int *s;
    unsigned long i = 0;

    (void)ps;
    (void)**src;
    s = *src;
    while (s[i] && i < n) {
        if ((unsigned)s[i] > 127) {
            filc_seterr(84);
            *src = s + i;
            return (unsigned long)-1;
        }
        if (dst)
            dst[i] = (char)s[i];
        i++;
    }
    if (!s[i]) {
        if (dst && i < n)
            dst[i] = 0;
        *src = 0;
    } else if (dst) {
        *src = s + i;
    }
    return i;
}

static int filc_acc(const unsigned char *p, unsigned long n);

static int filc_wacc(const int *p, unsigned long n)
{
    unsigned long i;
    int a = 0;

    for (i = 0; i < n; i++)
        a = (a + p[i]) & 255;
    return a;
}

/* The C locale is one byte. Only the caller's count is read.
 * A null destination counts and does not move the source. */
unsigned long mbsnrtowcs(int *dst, const char **src, unsigned long nmc,
    unsigned long len, void *ps)
{
    const char *s;
    unsigned long i, n;
    int sink;

    if (ps && filc_acc(ps, 8) == 256)
        return (unsigned long)-1;
    (void)*src;
    s = *src;
    if (nmc && filc_acc((const unsigned char *)s, nmc) == 256)
        return (unsigned long)-1;
    if (dst) {
        for (i = 0; i < len; i++) {
            sink = dst[i];
            dst[i] = sink;
        }
    }
    n = 0;
    if (!dst)
        len = (unsigned long)-1;
    while (n < nmc && n < len) {
        unsigned char c = (unsigned char)s[n];

        if (c == 0) {
            if (dst) {
                dst[n] = 0;
                *src = 0;
            }
            return n;
        }
        if (c >= 128) {
            filc_seterr(84);
            if (dst)
                *src = s + n;
            return (unsigned long)-1;
        }
        if (dst)
            dst[n] = c;
        n++;
    }
    if (dst && n)
        *src = s + n;
    return n;
}

unsigned long wcsnrtombs(char *dst, const int **src, unsigned long nwc,
    unsigned long len, void *ps)
{
    const int *s;
    unsigned long i, n;
    char sink;

    if (ps && filc_acc(ps, 8) == 256)
        return (unsigned long)-1;
    (void)*src;
    s = *src;
    if (nwc && filc_wacc(s, nwc) == 256)
        return (unsigned long)-1;
    if (dst) {
        for (i = 0; i < len; i++) {
            sink = dst[i];
            dst[i] = sink;
        }
    }
    n = 0;
    if (!dst)
        len = (unsigned long)-1;
    while (n < nwc && n < len) {
        unsigned wc = (unsigned)s[n];

        if (wc == 0) {
            if (dst) {
                dst[n] = 0;
                *src = 0;
            }
            return n;
        }
        if (wc > 127) {
            filc_seterr(84);
            if (dst)
                *src = s + n;
            return (unsigned long)-1;
        }
        if (dst)
            dst[n] = (char)wc;
        n++;
    }
    if (dst && n)
        *src = s + n;
    return n;
}

unsigned long wcslen(const int *s)
{
    unsigned long n = 0;

    while (s[n])
        n++;
    return n;
}

int *wcscpy(int *d, const int *s)
{
    unsigned long i = 0;

    for (;;) {
        d[i] = s[i];
        if (!s[i])
            break;
        i++;
    }
    return d;
}

int *wcsncpy(int *d, const int *s, unsigned long n)
{
    unsigned long i = 0;

    while (i < n && s[i]) {
        d[i] = s[i];
        i++;
    }
    while (i < n) {
        d[i] = 0;
        i++;
    }
    return d;
}

int *wcscat(int *d, const int *s)
{
    unsigned long i = 0;
    unsigned long j = 0;

    while (d[i])
        i++;
    for (;;) {
        d[i + j] = s[j];
        if (!s[j])
            break;
        j++;
    }
    return d;
}

/* C locale. NUL is zero columns. Bytes 32 through 126 are one column.
 * Every other code is -1. A count of zero does not read the string. */
static int filc_width(unsigned wc)
{
    if (wc == 0)
        return 0;
    if (wc >= 32 && wc <= 126)
        return 1;
    return -1;
}

int wcwidth(int wc)
{
    return filc_width((unsigned)wc);
}

int wcswidth(const int *s, unsigned long n)
{
    unsigned long i;
    int w = 0;

    for (i = 0; i < n; i++) {
        int c;

        if (!s[i])
            return w;
        c = filc_width((unsigned)s[i]);
        if (c < 0)
            return -1;
        w += c;
    }
    return w;
}

/* The return is the source length. n == 0 does not touch dest. */
unsigned long wcslcpy(int *d, const int *s, unsigned long n)
{
    unsigned long len = 0;
    unsigned long i;
    unsigned long copy;

    while (s[len])
        len++;
    if (n == 0)
        return len;
    copy = n - 1;
    if (copy > len)
        copy = len;
    for (i = 0; i < copy; i++)
        d[i] = s[i];
    d[copy] = 0;
    return len;
}

/* The return is both lengths added. n == 0 does not touch dest.
 * A destination with no NUL inside n is left unchanged. */
unsigned long wcslcat(int *d, const int *s, unsigned long n)
{
    unsigned long dlen = 0;
    unsigned long slen = 0;
    unsigned long i;
    unsigned long room;
    unsigned long copy;

    while (dlen < n && d[dlen])
        dlen++;
    while (s[slen])
        slen++;
    if (dlen >= n)
        return dlen + slen;
    room = n - dlen - 1;
    copy = room < slen ? room : slen;
    for (i = 0; i < copy; i++)
        d[dlen + i] = s[i];
    d[dlen + copy] = 0;
    return dlen + slen;
}

int *wcsncat(int *d, const int *s, unsigned long n)
{
    unsigned long i = 0;
    unsigned long j = 0;

    while (d[i])
        i++;
    while (j < n && s[j]) {
        d[i + j] = s[j];
        j++;
    }
    d[i + j] = 0;
    return d;
}

int wcscmp(const int *a, const int *b)
{
    for (;;) {
        unsigned ua = (unsigned)*a;
        unsigned ub = (unsigned)*b;

        if (ua != ub || ua == 0)
            return ua < ub ? -1 : ua > ub;
        a++;
        b++;
    }
}

int wcsncmp(const int *a, const int *b, unsigned long n)
{
    unsigned long i = 0;

    while (i < n) {
        unsigned ua = (unsigned)a[i];
        unsigned ub = (unsigned)b[i];

        if (ua != ub || ua == 0)
            return ua < ub ? -1 : ua > ub;
        i++;
    }
    return 0;
}

/* C locale: only A-Z folds. Other codes stay themselves. */
static int filc_nwstr(const int *s)
{
    unsigned long n = 0;

    while (s[n])
        n++;
    return (int)n;
}

static int filc_wcasecmp(const int *a, const int *b)
{
    if (filc_nwstr(a) < 0 || filc_nwstr(b) < 0)
        return 0;
    for (;;) {
        unsigned ua = (unsigned)*a;
        unsigned ub = (unsigned)*b;
        unsigned fa = filc_wlower(ua);
        unsigned fb = filc_wlower(ub);

        if (fa != fb || ua == 0)
            return (int)fa - (int)fb;
        a++;
        b++;
    }
}

static int filc_wncasecmp(const int *a, const int *b, unsigned long n)
{
    unsigned long i;

    if (n == 0)
        return 0;
    for (i = 0; i < n; i++) {
        unsigned ua = (unsigned)a[i];
        unsigned ub = (unsigned)b[i];
        unsigned fa = filc_wlower(ua);
        unsigned fb = filc_wlower(ub);

        if (fa != fb || ua == 0)
            return (int)fa - (int)fb;
    }
    return 0;
}

int wcscasecmp(const int *a, const int *b)
{
    return filc_wcasecmp(a, b);
}

int wcsncasecmp(const int *a, const int *b, unsigned long n)
{
    return filc_wncasecmp(a, b, n);
}

int wcscasecmp_l(const int *a, const int *b, void *loc)
{
    (void)loc;
    return filc_wcasecmp(a, b);
}

int wcsncasecmp_l(const int *a, const int *b, unsigned long n, void *loc)
{
    (void)loc;
    return filc_wncasecmp(a, b, n);
}

/* No locale. Order is the unsigned code point. The locale pointer is not read. */
static int filc_wcoll(const int *a, const int *b)
{
    for (;;) {
        unsigned ua = (unsigned)*a;
        unsigned ub = (unsigned)*b;

        if (ua != ub || ua == 0)
            return ua < ub ? -1 : ua > ub;
        a++;
        b++;
    }
}

static unsigned long filc_wxfrm(int *d, const int *s, unsigned long n)
{
    unsigned long len = 0;
    unsigned long i;
    unsigned long copy;

    while (s[len])
        len++;
    if (n == 0)
        return len;
    copy = n > len ? len + 1 : n;
    for (i = 0; i < copy; i++)
        d[i] = s[i];
    return len;
}

int wcscoll(const int *a, const int *b)
{
    return filc_wcoll(a, b);
}

int wcscoll_l(const int *a, const int *b, void *loc)
{
    (void)loc;
    return filc_wcoll(a, b);
}

unsigned long wcsxfrm(int *d, const int *s, unsigned long n)
{
    return filc_wxfrm(d, s, n);
}

unsigned long wcsxfrm_l(int *d, const int *s, unsigned long n, void *loc)
{
    (void)loc;
    return filc_wxfrm(d, s, n);
}

int *wcschr(const int *s, int c)
{
    for (;;) {
        if (*s == c)
            return (int *)s;
        if (!*s)
            return 0;
        s++;
    }
}

int *wcsrchr(const int *s, int c)
{
    const int *hit = 0;

    for (;;) {
        if (*s == c)
            hit = s;
        if (!*s)
            return (int *)hit;
        s++;
    }
}

unsigned long wcscspn(const int *s, const int *rej)
{
    unsigned long i = 0;

    while (s[i]) {
        unsigned long j = 0;

        while (rej[j]) {
            if (s[i] == rej[j])
                return i;
            j++;
        }
        i++;
    }
    return i;
}

unsigned long wcsspn(const int *s, const int *acc)
{
    unsigned long i = 0;

    while (s[i]) {
        unsigned long j = 0;
        int ok = 0;

        while (acc[j]) {
            if (s[i] == acc[j])
                ok = 1;
            j++;
        }
        if (!ok)
            return i;
        i++;
    }
    return i;
}

int *wcspbrk(const int *s, const int *acc)
{
    while (*s) {
        unsigned long j = 0;

        while (acc[j]) {
            if (*s == acc[j])
                return (int *)s;
            j++;
        }
        s++;
    }
    return 0;
}

int *wcsstr(const int *h, const int *n)
{
    if (!*n)
        return (int *)h;
    while (*h) {
        const int *a = h;
        const int *b = n;

        while (*a && *b && *a == *b) {
            a++;
            b++;
        }
        if (!*b)
            return (int *)h;
        h++;
    }
    return 0;
}

int *wcstok(int *s, const int *delim, int **save)
{
    int *p;
    unsigned long j;

    (void)*delim;
    if (!save)
        return 0;
    p = s ? s : *save;
    if (!p)
        return 0;
    for (;;) {
        int hit = 0;

        if (!*p)
            break;
        for (j = 0; delim[j]; j++) {
            if (*p == delim[j])
                hit = 1;
        }
        if (!hit)
            break;
        p++;
    }
    if (!*p) {
        *save = p;
        return 0;
    }
    s = p;
    while (*p) {
        int hit = 0;

        for (j = 0; delim[j]; j++) {
            if (*p == delim[j])
                hit = 1;
        }
        if (hit)
            break;
        p++;
    }
    if (*p) {
        *p = 0;
        p++;
    }
    *save = p;
    return s;
}

int *wmemchr(const int *s, int c, unsigned long n)
{
    unsigned long i;

    for (i = 0; i < n; i++) {
        if (s[i] == c)
            return (int *)(s + i);
    }
    return 0;
}

int wmemcmp(const int *a, const int *b, unsigned long n)
{
    unsigned long i;

    for (i = 0; i < n; i++) {
        unsigned ua = (unsigned)a[i];
        unsigned ub = (unsigned)b[i];

        if (ua != ub)
            return ua < ub ? -1 : 1;
    }
    return 0;
}

int *wmemcpy(int *d, const int *s, unsigned long n)
{
    unsigned long i;

    for (i = 0; i < n; i++)
        d[i] = s[i];
    return d;
}

int *wmemmove(int *d, const int *s, unsigned long n)
{
    unsigned long i;

    if (d < s) {
        for (i = 0; i < n; i++)
            d[i] = s[i];
    } else if (d > s) {
        i = n;
        while (i > 0) {
            i--;
            d[i] = s[i];
        }
    }
    return d;
}

int *wmemset(int *d, int c, unsigned long n)
{
    unsigned long i;

    for (i = 0; i < n; i++)
        d[i] = c;
    return d;
}

static int filc_digit(unsigned c)
{
    if (c >= '0' && c <= '9')
        return (int)(c - '0');
    if (c >= 'a' && c <= 'z')
        return (int)(c - 'a' + 10);
    if (c >= 'A' && c <= 'Z')
        return (int)(c - 'A' + 10);
    return -1;
}

static int filc_space(unsigned c)
{
    return c == ' ' || c == '\t' || c == '\n' || c == '\v'
        || c == '\f' || c == '\r';
}

static long long filc_imax(const char *s, char **end, int base)
{
    const char *start = s;
    const char *p;
    unsigned long long acc = 0;
    unsigned long long lim;
    unsigned long long ub;
    int neg = 0;
    int any = 0;
    int overflow = 0;
    int d;

    if (base < 0 || base == 1 || base > 36) {
        filc_seterr(22);
        if (end)
            *end = (char *)s;
        return 0;
    }
    p = s;
    while (filc_space((unsigned char)*p))
        p++;
    if (*p == '+' || *p == '-') {
        neg = *p == '-';
        p++;
    }
    if ((base == 0 || base == 16) && *p == '0'
        && (p[1] == 'x' || p[1] == 'X')) {
        d = filc_digit((unsigned char)p[2]);
        if (d >= 0 && d < 16) {
            p += 2;
            if (base == 0)
                base = 16;
        }
    }
    if (base == 0)
        base = *p == '0' ? 8 : 10;
    ub = (unsigned long long)base;
    lim = neg ? 9223372036854775807ULL + 1ULL : 9223372036854775807ULL;
    for (;;) {
        d = filc_digit((unsigned char)*p);
        if (d < 0 || d >= base)
            break;
        any = 1;
        if (!overflow) {
            if (acc > lim / ub
                || (acc == lim / ub && (unsigned long long)d > lim % ub))
                overflow = 1;
            else
                acc = acc * ub + (unsigned long long)d;
        }
        p++;
    }
    if (end)
        *end = (char *)(any ? p : start);
    if (!any)
        return 0;
    if (overflow) {
        filc_seterr(34);
        if (neg)
            return -9223372036854775807LL - 1;
        return 9223372036854775807LL;
    }
    if (neg) {
        if (acc > 9223372036854775807ULL)
            return -9223372036854775807LL - 1;
        return -(long long)acc;
    }
    return (long long)acc;
}

static unsigned long long filc_umax(const char *s, char **end, int base)
{
    const char *start = s;
    const char *p;
    unsigned long long acc = 0;
    int neg = 0;
    int any = 0;
    int overflow = 0;
    int d;

    if (base < 0 || base == 1 || base > 36) {
        filc_seterr(22);
        if (end)
            *end = (char *)s;
        return 0;
    }
    p = s;
    while (filc_space((unsigned char)*p))
        p++;
    if (*p == '+' || *p == '-') {
        neg = *p == '-';
        p++;
    }
    if ((base == 0 || base == 16) && *p == '0'
        && (p[1] == 'x' || p[1] == 'X')) {
        d = filc_digit((unsigned char)p[2]);
        if (d >= 0 && d < 16) {
            p += 2;
            if (base == 0)
                base = 16;
        }
    }
    if (base == 0)
        base = *p == '0' ? 8 : 10;
    for (;;) {
        d = filc_digit((unsigned char)*p);
        if (d < 0 || d >= base)
            break;
        any = 1;
        if (!overflow) {
            if (acc > ~0ULL / (unsigned)base
                || (acc == ~0ULL / (unsigned)base
                    && (unsigned)d > ~0ULL % (unsigned)base))
                overflow = 1;
            else
                acc = acc * (unsigned)base + (unsigned)d;
        }
        p++;
    }
    if (end)
        *end = (char *)(any ? p : start);
    if (!any)
        return 0;
    if (overflow) {
        filc_seterr(34);
        return ~0ULL;
    }
    if (neg)
        return 0ULL - acc;
    return acc;
}

static unsigned filc_wcopy(const int *s, char *buf, unsigned cap)
{
    unsigned i = 0;

    (void)*s;
    while (s[i] && i + 1 < cap) {
        if ((unsigned)s[i] > 127)
            break;
        buf[i] = (char)s[i];
        i++;
    }
    buf[i] = 0;
    return i;
}

long long strtoimax(const char *s, char **end, int base)
{
    (void)*s;
    return filc_imax(s, end, base);
}

unsigned long long strtoumax(const char *s, char **end, int base)
{
    (void)*s;
    return filc_umax(s, end, base);
}

long wcstol(const int *s, int **end, int base)
{
    char buf[256];
    char *e = 0;
    long v;

    filc_wcopy(s, buf, 256);
    v = (long)filc_imax(buf, end ? &e : 0, base);
    if (end)
        *end = (int *)s + (e - buf);
    return v;
}

long long wcstoll(const int *s, int **end, int base)
{
    char buf[256];
    char *e = 0;
    long long v;

    filc_wcopy(s, buf, 256);
    v = filc_imax(buf, end ? &e : 0, base);
    if (end)
        *end = (int *)s + (e - buf);
    return v;
}

unsigned long wcstoul(const int *s, int **end, int base)
{
    char buf[256];
    char *e = 0;
    unsigned long v;

    filc_wcopy(s, buf, 256);
    v = (unsigned long)filc_umax(buf, end ? &e : 0, base);
    if (end)
        *end = (int *)s + (e - buf);
    return v;
}

unsigned long long wcstoull(const int *s, int **end, int base)
{
    char buf[256];
    char *e = 0;
    unsigned long long v;

    filc_wcopy(s, buf, 256);
    v = filc_umax(buf, end ? &e : 0, base);
    if (end)
        *end = (int *)s + (e - buf);
    return v;
}

/* The locale pointer is not read. Conversion matches the plain call. */
long wcstol_l(const int *s, int **end, int base, void *loc)
{
    char buf[256];
    char *e = 0;
    long v;

    (void)loc;
    filc_wcopy(s, buf, 256);
    v = (long)filc_imax(buf, end ? &e : 0, base);
    if (end)
        *end = (int *)s + (e - buf);
    return v;
}

long long wcstoll_l(const int *s, int **end, int base, void *loc)
{
    char buf[256];
    char *e = 0;
    long long v;

    (void)loc;
    filc_wcopy(s, buf, 256);
    v = filc_imax(buf, end ? &e : 0, base);
    if (end)
        *end = (int *)s + (e - buf);
    return v;
}

unsigned long wcstoul_l(const int *s, int **end, int base, void *loc)
{
    char buf[256];
    char *e = 0;
    unsigned long v;

    (void)loc;
    filc_wcopy(s, buf, 256);
    v = (unsigned long)filc_umax(buf, end ? &e : 0, base);
    if (end)
        *end = (int *)s + (e - buf);
    return v;
}

unsigned long long wcstoull_l(const int *s, int **end, int base, void *loc)
{
    char buf[256];
    char *e = 0;
    unsigned long long v;

    (void)loc;
    filc_wcopy(s, buf, 256);
    v = filc_umax(buf, end ? &e : 0, base);
    if (end)
        *end = (int *)s + (e - buf);
    return v;
}

long long wcstoimax(const int *s, int **end, int base)
{
    char buf[256];
    char *e = 0;
    long long v;

    filc_wcopy(s, buf, 256);
    v = filc_imax(buf, end ? &e : 0, base);
    if (end)
        *end = (int *)s + (e - buf);
    return v;
}

unsigned long long wcstoumax(const int *s, int **end, int base)
{
    char buf[256];
    char *e = 0;
    unsigned long long v;

    filc_wcopy(s, buf, 256);
    v = filc_umax(buf, end ? &e : 0, base);
    if (end)
        *end = (int *)s + (e - buf);
    return v;
}

static long long filc_tz_times[512];
static unsigned char filc_tz_idx[512];
static int filc_tz_offv[32];
static unsigned char filc_tz_dst[32];
static unsigned char filc_tz_ab[32];
static char filc_tz_chars[64];
static unsigned filc_tz_nt, filc_tz_ny;
static int filc_tz_ready, filc_tz_ok;

static unsigned filc_be32(const unsigned char *p)
{
    return ((unsigned)p[0] << 24) | ((unsigned)p[1] << 16)
        | ((unsigned)p[2] << 8) | (unsigned)p[3];
}

static long long filc_be64(const unsigned char *p)
{
    unsigned long long hi = filc_be32(p);
    unsigned long long lo = filc_be32(p + 4);

    return (long long)((hi << 32) | lo);
}

static int filc_tz_parse(const unsigned char *b, long n, long off, int wide)
{
    unsigned ttisgmt, ttisstd, leap, timecnt, typecnt, charcnt;
    long p;
    unsigned i;

    if (off < 0 || n < off + 44)
        return 0;
    if (b[off] != 'T' || b[off + 1] != 'Z' || b[off + 2] != 'i'
        || b[off + 3] != 'f')
        return 0;
    ttisgmt = filc_be32(b + off + 20);
    ttisstd = filc_be32(b + off + 24);
    leap = filc_be32(b + off + 28);
    timecnt = filc_be32(b + off + 32);
    typecnt = filc_be32(b + off + 36);
    charcnt = filc_be32(b + off + 40);
    if (timecnt > 512 || typecnt > 32 || charcnt > 63)
        return 0;
    p = off + 44;
    if (wide) {
        if (n < p + (long)timecnt * 8)
            return 0;
        for (i = 0; i < timecnt; i++)
            filc_tz_times[i] = filc_be64(b + p + (long)i * 8);
        p += (long)timecnt * 8;
    } else {
        if (n < p + (long)timecnt * 4)
            return 0;
        for (i = 0; i < timecnt; i++)
            filc_tz_times[i] = (int)filc_be32(b + p + (long)i * 4);
        p += (long)timecnt * 4;
    }
    if (n < p + (long)timecnt + (long)typecnt * 6 + (long)charcnt)
        return 0;
    for (i = 0; i < timecnt; i++)
        filc_tz_idx[i] = b[p + i];
    p += timecnt;
    for (i = 0; i < typecnt; i++) {
        filc_tz_offv[i] = (int)filc_be32(b + p);
        filc_tz_dst[i] = b[p + 4];
        filc_tz_ab[i] = b[p + 5];
        p += 6;
    }
    for (i = 0; i < charcnt; i++)
        filc_tz_chars[i] = (char)b[p + i];
    filc_tz_chars[charcnt] = 0;
    filc_tz_nt = timecnt;
    filc_tz_ny = typecnt;
    (void)ttisgmt;
    (void)ttisstd;
    (void)leap;
    return 1;
}

static void filc_tz_load(void)
{
    unsigned char *buf;
    long fd, n, v1;
    unsigned timecnt, typecnt, charcnt, leap, ttisstd, ttisgmt;

    if (filc_tz_ready)
        return;
    filc_tz_ready = 1;
    fd = filc_syscall(2, (long)"/etc/localtime", 0, 0, 0, 0, 0);
    if (fd < 0)
        return;
    buf = filc_malloc(8192);
    if (!buf) {
        filc_syscall(3, fd, 0, 0, 0, 0, 0);
        return;
    }
    n = filc_syscall(0, fd, (long)buf, 8192, 0, 0, 0);
    filc_syscall(3, fd, 0, 0, 0, 0, 0);
    if (n < 44) {
        filc_free(buf, buf);
        return;
    }
    ttisgmt = filc_be32(buf + 20);
    ttisstd = filc_be32(buf + 24);
    leap = filc_be32(buf + 28);
    timecnt = filc_be32(buf + 32);
    typecnt = filc_be32(buf + 36);
    charcnt = filc_be32(buf + 40);
    v1 = 44 + (long)timecnt * 5 + (long)typecnt * 6 + (long)charcnt
        + (long)leap * 8 + (long)ttisstd + (long)ttisgmt;
    if (buf[4] >= '2' && filc_tz_parse(buf, n, v1, 1))
        filc_tz_ok = 1;
    else if (filc_tz_parse(buf, n, 0, 0))
        filc_tz_ok = 1;
    filc_free(buf, buf);
}

static int filc_tz_at(long long t, int *dst, const char **name)
{
    unsigned i, k, ty;
    const char *z;

    filc_tz_load();
    *dst = 0;
    *name = "GMT";
    if (!filc_tz_ok || !filc_tz_ny)
        return 0;
    if (!filc_tz_nt || t < filc_tz_times[0]) {
        ty = 0;
        for (i = 0; i < filc_tz_ny; i++) {
            if (!filc_tz_dst[i]) {
                ty = i;
                break;
            }
        }
    } else {
        k = 0;
        for (i = 0; i < filc_tz_nt; i++) {
            if (filc_tz_times[i] <= t)
                k = i;
            else
                break;
        }
        ty = filc_tz_idx[k];
        if (ty >= filc_tz_ny)
            ty = 0;
    }
    *dst = filc_tz_dst[ty] ? 1 : 0;
    z = filc_tz_chars + filc_tz_ab[ty];
    if (filc_tz_ab[ty] < 64)
        *name = z;
    return filc_tz_offv[ty];
}

static int filc_mdays(int year, int mon)
{
    static const int d[12] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int n = d[mon];

    if (mon == 1 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
        n = 29;
    return n;
}

static int filc_yday(int year, int mon, int mday)
{
    static const int acc[12] = {
        0, 31, 59, 90, 120, 151, 181, 212, 243, 273, 304, 334
    };
    int y = acc[mon] + mday - 1;

    if (mon > 1 && ((year % 4 == 0 && year % 100 != 0) || year % 400 == 0))
        y++;
    return y;
}

static long long filc_days(int y, int m, int d)
{
    int era;
    unsigned yoe, doy, doe;

    y -= m <= 2;
    era = y >= 0 ? y / 400 : (y - 399) / 400;
    yoe = (unsigned)(y - era * 400);
    doy = (153u * (unsigned)(m + (m > 2 ? -3 : 9)) + 2u) / 5u + (unsigned)d - 1u;
    doe = yoe * 365u + yoe / 4u - yoe / 100u + doy;
    return (long long)era * 146097 + (long long)doe - 719468;
}

static void filc_civil(long long z, int *y, int *m, int *d)
{
    long long era;
    unsigned doe, yoe, doy, mp, day, mon;
    long long year;

    z += 719468;
    era = z >= 0 ? z / 146097 : (z - 146096) / 146097;
    doe = (unsigned)(z - era * 146097);
    yoe = (doe - doe / 1460 + doe / 36524 - doe / 146096) / 365;
    year = (long long)yoe + era * 400;
    doy = doe - (365u * yoe + yoe / 4u - yoe / 100u);
    mp = (5u * doy + 2u) / 153u;
    day = doy - (153u * mp + 2u) / 5u + 1u;
    mon = mp + (mp < 10 ? 3 : -9);
    year += mon <= 2;
    *y = (int)year;
    *m = (int)mon;
    *d = (int)day;
}

static void filc_fill_tm(struct filc_tm *tm, long long local, int off,
    int dst, const char *zone)
{
    long long days, sec;
    int y, m, d, sod;

    if (local >= 0) {
        days = local / 86400;
        sod = (int)(local % 86400);
    } else {
        days = -((-local + 86399) / 86400);
        sod = (int)(local - days * 86400);
        if (sod < 0) {
            sod += 86400;
            days--;
        }
    }
    sec = sod;
    tm->tm_hour = (int)(sec / 3600);
    sec %= 3600;
    tm->tm_min = (int)(sec / 60);
    tm->tm_sec = (int)(sec % 60);
    filc_civil(days, &y, &m, &d);
    tm->tm_year = y - 1900;
    tm->tm_mon = m - 1;
    tm->tm_mday = d;
    tm->tm_wday = (int)((days + 4) % 7);
    if (tm->tm_wday < 0)
        tm->tm_wday += 7;
    tm->tm_yday = filc_yday(y, m - 1, d);
    tm->tm_isdst = dst;
    tm->tm_gmtoff = off;
    tm->tm_zone = zone;
}

static struct filc_tm filc_tm_buf;
static char filc_asc_buf[26];

static void filc_touch(void *p, int n)
{
    char *b = p;
    int i;
    char sink;

    for (i = 0; i < n; i++) {
        sink = b[i];
        b[i] = sink;
    }
}

static void filc_break(struct filc_tm *tm, long long utc, int local)
{
    int off = 0;
    int dst = 0;
    const char *zone = "GMT";
    long long shown = utc;

    if (local) {
        off = filc_tz_at(utc, &dst, &zone);
        shown = utc + off;
    }
    filc_fill_tm(tm, shown, off, dst, zone);
}

static struct filc_tm *filc_from_utc(long long utc, int local)
{
    filc_break(&filc_tm_buf, utc, local);
    return &filc_tm_buf;
}

struct filc_tm *gmtime(const long *tp)
{
    (void)*tp;
    return filc_from_utc(*tp, 0);
}

struct filc_tm *localtime(const long *tp)
{
    (void)*tp;
    return filc_from_utc(*tp, 1);
}

static long long filc_norm_local(struct filc_tm *tm)
{
    long long sec = tm->tm_sec;
    long long min = tm->tm_min;
    long long hour = tm->tm_hour;
    long long day = tm->tm_mday;
    long long mon = tm->tm_mon;
    long long year = (long long)tm->tm_year + 1900;
    long long days;
    int guard = 0;

    min += sec / 60;
    sec %= 60;
    if (sec < 0) {
        sec += 60;
        min--;
    }
    hour += min / 60;
    min %= 60;
    if (min < 0) {
        min += 60;
        hour--;
    }
    day += hour / 24;
    hour %= 24;
    if (hour < 0) {
        hour += 24;
        day--;
    }
    year += mon / 12;
    mon %= 12;
    if (mon < 0) {
        mon += 12;
        year--;
    }
    while (day > filc_mdays((int)year, (int)mon) && guard < 4000) {
        day -= filc_mdays((int)year, (int)mon);
        mon++;
        if (mon == 12) {
            mon = 0;
            year++;
        }
        guard++;
    }
    while (day <= 0 && guard < 8000) {
        mon--;
        if (mon < 0) {
            mon = 11;
            year--;
        }
        day += filc_mdays((int)year, (int)mon);
        guard++;
    }
    tm->tm_sec = (int)sec;
    tm->tm_min = (int)min;
    tm->tm_hour = (int)hour;
    tm->tm_mday = (int)day;
    tm->tm_mon = (int)mon;
    tm->tm_year = (int)(year - 1900);
    days = filc_days((int)year, (int)mon + 1, (int)day);
    tm->tm_wday = (int)((days + 4) % 7);
    if (tm->tm_wday < 0)
        tm->tm_wday += 7;
    tm->tm_yday = filc_yday((int)year, (int)mon, (int)day);
    return days * 86400 + hour * 3600 + min * 60 + sec;
}

static long filc_mktime(struct filc_tm *tm)
{
    long long local, utc;
    int off, off2, dst, dst2;
    const char *zone, *zone2;

    (void)tm->tm_sec;
    local = filc_norm_local(tm);
    off = filc_tz_at(local, &dst, &zone);
    utc = local - off;
    off2 = filc_tz_at(utc, &dst2, &zone2);
    if (off2 != off)
        utc = local - off2;
    off = filc_tz_at(utc, &dst, &zone);
    tm->tm_isdst = dst;
    tm->tm_gmtoff = off;
    tm->tm_zone = zone;
    return (long)utc;
}

long mktime(struct filc_tm *tm)
{
    return filc_mktime(tm);
}

long timelocal(struct filc_tm *tm)
{
    return filc_mktime(tm);
}

/* C11: alignment is a power of two and size is a multiple of it.
 * Failure sets errno. The object is exactly size bytes. */
void *aligned_alloc(unsigned long align, unsigned long size)
{
    void *p;

    if (!align || (align & (align - 1)) || (size % align)) {
        filc_seterr(22);
        filc_set_ret(0);
        return 0;
    }
    p = filc_aligned_alloc(align, size);
    if (!p) {
        filc_seterr(12);
        filc_set_ret(0);
        return 0;
    }
    return p;
}

/* Returns an errno value and does not set errno. A bad alignment
 * leaves the slot unchanged. The slot is read before that check. */
int posix_memalign(void **memptr, unsigned long alignment, unsigned long size)
{
    void *p;
    unsigned long probe;

    probe = *(unsigned long *)memptr;
    (void)probe;
    if (!alignment || (alignment & (alignment - 1))
        || (alignment & (sizeof(void *) - 1)))
        return 22;
    if (size)
        p = filc_memalign(alignment, size);
    else
        p = filc_malloc(0);
    if (!p)
        return 12;
    *memptr = p;
    return 0;
}

static char *filc_asc(const struct filc_tm *tm, char *buf)
{
    static const char *wdays[] = {
        "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"
    };
    static const char *mons[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    int i;
    int year = tm->tm_year + 1900;
    int day = tm->tm_mday;
    const char *w = "???";
    const char *mo = "???";

    if (tm->tm_wday >= 0 && tm->tm_wday < 7)
        w = wdays[tm->tm_wday];
    if (tm->tm_mon >= 0 && tm->tm_mon < 12)
        mo = mons[tm->tm_mon];
    for (i = 0; i < 26; i++)
        buf[i] = 0;
    buf[0] = w[0];
    buf[1] = w[1];
    buf[2] = w[2];
    buf[3] = ' ';
    buf[4] = mo[0];
    buf[5] = mo[1];
    buf[6] = mo[2];
    buf[7] = ' ';
    buf[8] = day >= 10 ? (char)('0' + day / 10) : ' ';
    buf[9] = (char)('0' + day % 10);
    buf[10] = ' ';
    buf[11] = (char)('0' + tm->tm_hour / 10);
    buf[12] = (char)('0' + tm->tm_hour % 10);
    buf[13] = ':';
    buf[14] = (char)('0' + tm->tm_min / 10);
    buf[15] = (char)('0' + tm->tm_min % 10);
    buf[16] = ':';
    buf[17] = (char)('0' + tm->tm_sec / 10);
    buf[18] = (char)('0' + tm->tm_sec % 10);
    buf[19] = ' ';
    buf[20] = (char)('0' + (year / 1000) % 10);
    buf[21] = (char)('0' + (year / 100) % 10);
    buf[22] = (char)('0' + (year / 10) % 10);
    buf[23] = (char)('0' + year % 10);
    buf[24] = '\n';
    buf[25] = 0;
    return buf;
}

char *asctime(const struct filc_tm *tm)
{
    (void)tm->tm_sec;
    return filc_asc(tm, filc_asc_buf);
}

char *asctime_r(const struct filc_tm *tm, char *buf)
{
    filc_touch((void *)tm, 56);
    filc_touch(buf, 26);
    return filc_asc(tm, buf);
}

char *ctime(const long *tp)
{
    return filc_asc(filc_from_utc(*tp, 1), filc_asc_buf);
}

char *ctime_r(const long *tp, char *buf)
{
    struct filc_tm tm;

    filc_touch((void *)tp, 8);
    filc_touch(buf, 26);
    filc_break(&tm, *tp, 1);
    return filc_asc(&tm, buf);
}

static int filc_app(char *dst, int n, int cap, const char *s)
{
    while (*s) {
        if (n >= cap)
            return -1;
        dst[n++] = *s++;
    }
    return n;
}

static int filc_app2(char *dst, int n, int cap, int v)
{
    if (n + 2 > cap)
        return -1;
    dst[n] = (char)('0' + (v / 10) % 10);
    dst[n + 1] = (char)('0' + v % 10);
    return n + 2;
}

static unsigned long filc_strftime(char *dst, unsigned long max, const char *fmt,
    const struct filc_tm *tm)
{
    char tmp[128];
    int n = 0;
    const char *f;
    static const char *wdays[] = {
        "Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"
    };
    static const char *wdays_l[] = {
        "Sunday", "Monday", "Tuesday", "Wednesday",
        "Thursday", "Friday", "Saturday"
    };
    static const char *mons[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    static const char *mons_l[] = {
        "January", "February", "March", "April", "May", "June",
        "July", "August", "September", "October", "November", "December"
    };

    (void)*fmt;
    (void)tm->tm_sec;
    f = fmt;
    while (*f) {
        if (*f != '%') {
            if (n >= 127)
                return 0;
            tmp[n++] = *f++;
            continue;
        }
        f++;
        if (*f == '%') {
            n = filc_app(tmp, n, 127, "%");
            f++;
        } else if (*f == 'Y') {
            char yb[8];
            int y = tm->tm_year + 1900;

            yb[0] = (char)('0' + (y / 1000) % 10);
            yb[1] = (char)('0' + (y / 100) % 10);
            yb[2] = (char)('0' + (y / 10) % 10);
            yb[3] = (char)('0' + y % 10);
            yb[4] = 0;
            n = filc_app(tmp, n, 127, yb);
            f++;
        } else if (*f == 'm') {
            n = filc_app2(tmp, n, 127, tm->tm_mon + 1);
            f++;
        } else if (*f == 'd') {
            n = filc_app2(tmp, n, 127, tm->tm_mday);
            f++;
        } else if (*f == 'H') {
            n = filc_app2(tmp, n, 127, tm->tm_hour);
            f++;
        } else if (*f == 'M') {
            n = filc_app2(tmp, n, 127, tm->tm_min);
            f++;
        } else if (*f == 'S') {
            n = filc_app2(tmp, n, 127, tm->tm_sec);
            f++;
        } else if (*f == 'a' && tm->tm_wday >= 0 && tm->tm_wday < 7) {
            n = filc_app(tmp, n, 127, wdays[tm->tm_wday]);
            f++;
        } else if (*f == 'A' && tm->tm_wday >= 0 && tm->tm_wday < 7) {
            n = filc_app(tmp, n, 127, wdays_l[tm->tm_wday]);
            f++;
        } else if (*f == 'b' && tm->tm_mon >= 0 && tm->tm_mon < 12) {
            n = filc_app(tmp, n, 127, mons[tm->tm_mon]);
            f++;
        } else if (*f == 'B' && tm->tm_mon >= 0 && tm->tm_mon < 12) {
            n = filc_app(tmp, n, 127, mons_l[tm->tm_mon]);
            f++;
        } else if (*f == 'Z') {
            const char *z = tm->tm_zone ? tm->tm_zone : "GMT";

            n = filc_app(tmp, n, 127, z);
            f++;
        } else if (*f == 'F') {
            n = filc_app(tmp, n, 127, "F");
            f++;
        } else {
            if (n >= 127)
                return 0;
            tmp[n++] = (char)*f++;
        }
        if (n < 0)
            return 0;
    }
    if ((unsigned long)n + 1 > max)
        return 0;
    {
        int i;

        for (i = 0; i < n; i++)
            dst[i] = tmp[i];
        dst[n] = 0;
    }
    return (unsigned long)n;
}

unsigned long strftime(char *dst, unsigned long max, const char *fmt,
    const struct filc_tm *tm)
{
    return filc_strftime(dst, max, fmt, tm);
}

unsigned long strftime_l(char *dst, unsigned long max, const char *fmt,
    const struct filc_tm *tm, void *loc)
{
    (void)loc;
    return filc_strftime(dst, max, fmt, tm);
}

static unsigned long filc_wcsftime(int *dst, unsigned long max, const int *fmt,
    const struct filc_tm *tm)
{
    char narrow[128];
    char out[128];
    unsigned long n;
    unsigned long i;

    (void)*fmt;
    i = 0;
    while (fmt[i] && i < 127) {
        if ((unsigned)fmt[i] > 127)
            return 0;
        narrow[i] = (char)fmt[i];
        i++;
    }
    narrow[i] = 0;
    n = filc_strftime(out, 128, narrow, tm);
    if (!n && out[0] == 0 && max > 0) {
        /* strftime returns 0 both for an empty format and for overflow.
         * An empty format still writes a NUL when max > 0. */
    }
    if (n + 1 > max)
        return 0;
    if (max == 0)
        return 0;
    for (i = 0; i < n; i++)
        dst[i] = (unsigned char)out[i];
    dst[n] = 0;
    return n;
}

unsigned long wcsftime(int *dst, unsigned long max, const int *fmt,
    const struct filc_tm *tm)
{
    return filc_wcsftime(dst, max, fmt, tm);
}

unsigned long wcsftime_l(int *dst, unsigned long max, const int *fmt,
    const struct filc_tm *tm, void *loc)
{
    (void)loc;
    return filc_wcsftime(dst, max, fmt, tm);
}

static int filc_nstr(const char *s)
{
    int n = 0;

    while (s[n])
        n++;
    return n;
}

static int filc_num(const char **ps, int *out)
{
    const char *s = *ps;
    int n = 0;
    int v = 0;

    while (n < 9 && *s >= '0' && *s <= '9') {
        v = v * 10 + (*s - '0');
        s++;
        n++;
    }
    if (n == 0)
        return 0;
    *ps = s;
    *out = v;
    return 1;
}

static char *filc_strptime(const char *src, const char *fmt, struct filc_tm *tm)
{
    const char *s = src;
    const char *f = fmt;
    int v;

    if (filc_nstr(src) < 0 || filc_nstr(fmt) < 0)
        return 0;
    if (fmt[0])
        filc_touch(tm, 56);
    while (*f) {
        if (filc_space((unsigned char)*f)) {
            while (filc_space((unsigned char)*s))
                s++;
            while (filc_space((unsigned char)*f))
                f++;
            continue;
        }
        if (*f != '%') {
            if (*s != *f)
                return 0;
            s++;
            f++;
            continue;
        }
        f++;
        if (*f == '%') {
            if (*s != '%')
                return 0;
            s++;
            f++;
        } else if (*f == 'n' || *f == 't') {
            while (filc_space((unsigned char)*s))
                s++;
            f++;
        } else if (*f == 'Y') {
            if (!filc_num(&s, &v))
                return 0;
            tm->tm_year = v - 1900;
            f++;
        } else if (*f == 'm') {
            if (!filc_num(&s, &v))
                return 0;
            tm->tm_mon = v - 1;
            f++;
        } else if (*f == 'd') {
            if (!filc_num(&s, &v))
                return 0;
            tm->tm_mday = v;
            f++;
        } else if (*f == 'H') {
            if (!filc_num(&s, &v))
                return 0;
            tm->tm_hour = v;
            f++;
        } else if (*f == 'M') {
            if (!filc_num(&s, &v))
                return 0;
            tm->tm_min = v;
            f++;
        } else if (*f == 'S') {
            if (!filc_num(&s, &v))
                return 0;
            tm->tm_sec = v;
            f++;
        } else {
            return 0;
        }
    }
    return (char *)s;
}

char *strptime(const char *src, const char *fmt, struct filc_tm *tm)
{
    return filc_strptime(src, fmt, tm);
}

char *strptime_l(const char *src, const char *fmt, struct filc_tm *tm, void *loc)
{
    (void)loc;
    return filc_strptime(src, fmt, tm);
}

long time(long *t)
{
    struct { long sec; long nsec; } ts;
    long r;

    r = filc_syscall(228, 0, (long)&ts, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    if (t)
        *t = ts.sec;
    return ts.sec;
}

long clock(void)
{
    struct { long sec; long nsec; } ts;
    long r;

    r = filc_syscall(228, 2, (long)&ts, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return ts.sec * 1000000L + ts.nsec / 1000L;
}

double difftime(long a, long b)
{
    return (double)(a - b);
}

struct filc_tm *gmtime_r(const long *tp, struct filc_tm *out)
{
    filc_touch((void *)tp, 8);
    if (!out)
        return 0;
    filc_touch(out, 56);
    filc_break(out, *tp, 0);
    return out;
}

struct filc_tm *localtime_r(const long *tp, struct filc_tm *out)
{
    filc_touch((void *)tp, 8);
    filc_touch(out, 56);
    filc_break(out, *tp, 1);
    return out;
}

long timegm(struct filc_tm *tm)
{
    long long sec;

    filc_touch(tm, 56);
    sec = filc_norm_local(tm);
    tm->tm_isdst = 0;
    tm->tm_gmtoff = 0;
    tm->tm_zone = "GMT";
    return (long)sec;
}

int clock_gettime(int clk, void *tp)
{
    struct { long sec; long nsec; } ts;
    long r;

    filc_touch(tp, 16);
    r = filc_syscall(228, clk, (long)&ts, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    ((long *)tp)[0] = ts.sec;
    ((long *)tp)[1] = ts.nsec;
    return 0;
}

int clock_getres(int clk, void *tp)
{
    struct { long sec; long nsec; } ts;
    long r;

    if (tp)
        filc_touch(tp, 16);
    r = filc_syscall(229, clk, tp ? (long)&ts : 0, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    if (tp) {
        ((long *)tp)[0] = ts.sec;
        ((long *)tp)[1] = ts.nsec;
    }
    return 0;
}

int gettimeofday(void *tv, void *tz)
{
    struct { long sec; long usec; } tvv;
    int zone[2];
    long r;

    if (tv)
        filc_touch(tv, 16);
    if (tz)
        filc_touch(tz, 8);
    r = filc_syscall(96, tv ? (long)&tvv : 0, tz ? (long)zone : 0, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    if (tv) {
        ((long *)tv)[0] = tvv.sec;
        ((long *)tv)[1] = tvv.usec;
    }
    if (tz) {
        ((int *)tz)[0] = zone[0];
        ((int *)tz)[1] = zone[1];
    }
    return 0;
}

int nanosleep(const void *req, void *rem)
{
    struct { long sec; long nsec; } rq, rm;
    long r;

    filc_touch((void *)req, 16);
    if (rem)
        filc_touch(rem, 16);
    rq.sec = ((long *)req)[0];
    rq.nsec = ((long *)req)[1];
    r = filc_syscall(35, (long)&rq, rem ? (long)&rm : 0, 0, 0, 0, 0);
    if (r < 0) {
        if (rem && r == -4) {
            ((long *)rem)[0] = rm.sec;
            ((long *)rem)[1] = rm.nsec;
        }
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

/* The kernel returns a negative errno. POSIX returns that errno
 * as a positive int and leaves errno alone. */
int clock_nanosleep(int clk, int flags, const void *req, void *rem)
{
    struct { long sec; long nsec; } rq, rm;
    long r;

    filc_touch((void *)req, 16);
    if (rem)
        filc_touch(rem, 16);
    rq.sec = ((long *)req)[0];
    rq.nsec = ((long *)req)[1];
    r = filc_syscall(230, clk, flags, (long)&rq, rem ? (long)&rm : 0, 0, 0);
    if (r < 0) {
        if (rem && r == -4 && (flags & 1) == 0) {
            ((long *)rem)[0] = rm.sec;
            ((long *)rem)[1] = rm.nsec;
        }
        return (int)-r;
    }
    return 0;
}

long times(void *buf)
{
    struct { long u, s, cu, cs; } t;
    long r;

    if (buf)
        filc_touch(buf, 32);
    r = filc_syscall(100, buf ? (long)&t : 0, 0, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    if (buf) {
        ((long *)buf)[0] = t.u;
        ((long *)buf)[1] = t.s;
        ((long *)buf)[2] = t.cu;
        ((long *)buf)[3] = t.cs;
    }
    return r;
}

typedef void (*filc_sigh)(int);

filc_sigh signal(int sig, filc_sigh handler)
{
    struct {
        void (*fn)(int);
        unsigned long flags;
        void (*restorer)(void);
        unsigned long mask;
    } act, old;
    long r;

    filc_note_signal(sig, (void *)handler);
    act.fn = handler;
    act.flags = 0x04000000ul | 0x10000000ul;
    act.restorer = filc_sig_restore;
    act.mask = 0;
    old.fn = 0;
    r = filc_syscall(13, sig, (long)&act, (long)&old, 8, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return (filc_sigh)-1;
    }
    return old.fn;
}

int raise(int sig)
{
    long pid = filc_syscall(39, 0, 0, 0, 0, 0, 0);
    long r;

    if (pid < 0) {
        filc_seterr((int)-pid);
        return -1;
    }
    r = filc_syscall(62, pid, sig, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

int _setjmp(void *env)
{
    unsigned long *p = env;
    int i;

    for (i = 0; i < 25; i++) {
        unsigned long v = p[i];

        p[i] = v;
    }
    filc_jmp_save(env);
    return filc_raw_setjmp(env);
}

void longjmp(void *env, int val)
{
    unsigned long *p = env;
    int i;

    for (i = 0; i < 25; i++) {
        unsigned long v = p[i];

        (void)v;
    }
    filc_jmp_restore(env);
    filc_raw_longjmp(env, val);
}

#define FILC_WFILL() \
    do { \
        const int *_f = fmt; \
        len = 0; \
        bad = 0; \
        (void)*_f; \
        while (*_f && !bad) { \
            if (*_f != '%') { \
                if ((unsigned)*_f > 127 || len >= 127) \
                    bad = 1; \
                else \
                    tmp[len++] = (char)*_f; \
                _f++; \
                continue; \
            } \
            _f++; \
            if (*_f == '%') { \
                if (len >= 127) bad = 1; else tmp[len++] = '%'; \
                _f++; \
            } else if (*_f == 'd') { \
                int _v = va_arg(ap, int); \
                char _dg[16]; \
                int _nd = 0; \
                unsigned _u; \
                if (_v < 0) { \
                    if (len >= 127) bad = 1; else tmp[len++] = '-'; \
                    _u = 0u - (unsigned)_v; \
                } else { \
                    _u = (unsigned)_v; \
                } \
                if (_u == 0) \
                    _dg[_nd++] = '0'; \
                while (_u) { \
                    _dg[_nd++] = (char)('0' + _u % 10); \
                    _u /= 10; \
                } \
                while (_nd > 0 && !bad) { \
                    _nd--; \
                    if (len >= 127) bad = 1; else tmp[len++] = _dg[_nd]; \
                } \
                _f++; \
            } else if (*_f == 's') { \
                const char *_s = va_arg(ap, const char *); \
                (void)*_s; \
                while (*_s && !bad) { \
                    if (len >= 127) bad = 1; else tmp[len++] = *_s; \
                    _s++; \
                } \
                _f++; \
            } else { \
                bad = 1; \
            } \
        } \
        if (!bad) \
            tmp[len] = 0; \
    } while (0)

int swprintf(int *buf, unsigned long n, const int *fmt, ...)
{
    char tmp[128];
    int len, bad, i;
    va_list ap;

    va_start(ap, fmt);
    FILC_WFILL();
    va_end(ap);
    if (bad)
        return -1;
    if (n == 0 || (unsigned long)len + 1 > n)
        return -1;
    for (i = 0; i < len; i++)
        buf[i] = (unsigned char)tmp[i];
    buf[len] = 0;
    return len;
}

extern struct filc_wf *stdout;

int fwprintf(struct filc_wf *fp, const int *fmt, ...)
{
    char tmp[128];
    int len, bad;
    long wr;
    va_list ap;

    (void)fp->fd;
    va_start(ap, fmt);
    FILC_WFILL();
    va_end(ap);
    if (bad)
        return -1;
    if ((fp->flags & 2) == 0) {
        filc_seterr(9);
        return -1;
    }
    if (len) {
        wr = filc_syscall(1, fp->fd, (long)tmp, (long)len, 0, 0, 0);
        if (wr < 0) {
            filc_seterr((int)-wr);
            return -1;
        }
    }
    return len;
}

int wprintf(const int *fmt, ...)
{
    char tmp[128];
    int len, bad;
    long wr;
    va_list ap;
    struct filc_wf *fp = stdout;

    (void)fp->fd;
    va_start(ap, fmt);
    FILC_WFILL();
    va_end(ap);
    if (bad)
        return -1;
    if (len) {
        wr = filc_syscall(1, fp->fd, (long)tmp, (long)len, 0, 0, 0);
        if (wr < 0) {
            filc_seterr((int)-wr);
            return -1;
        }
    }
    return len;
}


extern struct filc_wf *stdin;

static int filc_wget(struct filc_wf *fp)
{
    unsigned char c;
    long r;

    (void)fp->fd;
    if (fp->flags & 16) {
        fp->flags &= ~16;
        return fp->ungot;
    }
    if ((fp->flags & 1) == 0) {
        fp->flags |= 8;
        filc_seterr(9);
        return -1;
    }
    r = filc_syscall(0, fp->fd, (long)&c, 1, 0, 0, 0);
    if (r == 0) {
        fp->flags |= 4;
        return -1;
    }
    if (r < 0) {
        fp->flags |= 8;
        filc_seterr((int)-r);
        return -1;
    }
    return c;
}

int fgetwc(struct filc_wf *fp)
{
    return filc_wget(fp);
}

int getwc(struct filc_wf *fp)
{
    return filc_wget(fp);
}

int getwchar(void)
{
    return filc_wget(stdin);
}

static int filc_wput(int wc, struct filc_wf *fp)
{
    unsigned char c;
    long r;

    (void)fp->fd;
    if ((unsigned)wc > 255) {
        filc_seterr(84);
        return -1;
    }
    if ((fp->flags & 2) == 0) {
        fp->flags |= 8;
        filc_seterr(9);
        return -1;
    }
    c = (unsigned char)wc;
    r = filc_syscall(1, fp->fd, (long)&c, 1, 0, 0, 0);
    if (r < 0) {
        fp->flags |= 8;
        filc_seterr((int)-r);
        return -1;
    }
    return wc;
}

int fputwc(int wc, struct filc_wf *fp)
{
    return filc_wput(wc, fp);
}

int putwc(int wc, struct filc_wf *fp)
{
    return filc_wput(wc, fp);
}

int putwchar(int wc)
{
    return filc_wput(wc, stdout);
}

static int filc_wunget(int wc, struct filc_wf *fp)
{
    if (wc < 0)
        return -1;
    fp->ungot = wc;
    fp->flags |= 16;
    fp->flags &= ~4;
    return wc;
}

int ungetwc(int wc, struct filc_wf *fp)
{
    return filc_wunget(wc, fp);
}

int *fgetws(int *s, int n, struct filc_wf *fp)
{
    int i = 0;
    int c;

    if (n < 1) {
        filc_seterr(22);
        return 0;
    }
    if (n == 1) {
        s[0] = 0;
        return s;
    }
    while (i < n - 1) {
        c = filc_wget(fp);
        if (c < 0)
            break;
        s[i++] = c;
        if (c == '\n')
            break;
    }
    if (i == 0)
        return 0;
    s[i] = 0;
    return s;
}

int fputws(const int *s, struct filc_wf *fp)
{
    (void)s[0];
    while (*s) {
        if (filc_wput(*s++, fp) < 0)
            return -1;
    }
    return 0;
}

int fwide(struct filc_wf *fp, int mode)
{
    if (mode > 0) {
        fp->flags |= 64;
        fp->flags &= ~128;
        return 1;
    }
    if (mode < 0) {
        fp->flags |= 128;
        fp->flags &= ~64;
        return -1;
    }
    if (fp->flags & 64)
        return 1;
    if (fp->flags & 128)
        return -1;
    return 0;
}

static int filc_wout(struct filc_wf *fp, const char *tmp, int len)
{
    long wr;

    if ((fp->flags & 2) == 0) {
        filc_seterr(9);
        return -1;
    }
    if (len) {
        wr = filc_syscall(1, fp->fd, (long)tmp, (long)len, 0, 0, 0);
        if (wr < 0) {
            filc_seterr((int)-wr);
            return -1;
        }
    }
    return len;
}

int vfwprintf(struct filc_wf *fp, const int *fmt, va_list ap)
{
    char tmp[128];
    int len, bad;

    (void)fp->fd;
    FILC_WFILL();
    if (bad)
        return -1;
    return filc_wout(fp, tmp, len);
}

int vwprintf(const int *fmt, va_list ap)
{
    char tmp[128];
    int len, bad;
    struct filc_wf *fp = stdout;

    (void)fp->fd;
    FILC_WFILL();
    if (bad)
        return -1;
    return filc_wout(fp, tmp, len);
}

int vswprintf(int *buf, unsigned long n, const int *fmt, va_list ap)
{
    char tmp[128];
    int len, bad, i;

    FILC_WFILL();
    if (bad)
        return -1;
    if (n == 0 || (unsigned long)len + 1 > n)
        return -1;
    for (i = 0; i < len; i++)
        buf[i] = (unsigned char)tmp[i];
    buf[len] = 0;
    return len;
}

static int filc_wscan_d(struct filc_wf *fp, int *out)
{
    int c, any = 0, sign = 1;
    unsigned u = 0;

    c = filc_wget(fp);
    while (c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\v' || c == '\f')
        c = filc_wget(fp);
    if (c == '+' || c == '-') {
        if (c == '-')
            sign = -1;
        c = filc_wget(fp);
    }
    while (c >= '0' && c <= '9') {
        any = 1;
        u = u * 10u + (unsigned)(c - '0');
        c = filc_wget(fp);
    }
    if (c >= 0)
        filc_wunget(c, fp);
    if (!any)
        return 0;
    *out = sign < 0 ? (int)(0u - u) : (int)u;
    return 1;
}

static int filc_wscan(struct filc_wf *fp, const int *fmt, va_list ap)
{
    int n = 0;

    (void)fmt[0];
    while (*fmt) {
        if (*fmt == '%') {
            fmt++;
            if (*fmt == 'd') {
                if (!filc_wscan_d(fp, va_arg(ap, int *)))
                    return n ? n : -1;
                n++;
                fmt++;
            } else if (*fmt == '%') {
                int c = filc_wget(fp);
                if (c != '%')
                    return n;
                fmt++;
            } else
                return n;
        } else {
            int c = filc_wget(fp);
            if (c != *fmt)
                return n;
            fmt++;
        }
    }
    return n;
}

int vfwscanf(struct filc_wf *fp, const int *fmt, va_list ap)
{
    (void)fp->fd;
    return filc_wscan(fp, fmt, ap);
}

int vwscanf(const int *fmt, va_list ap)
{
    return filc_wscan(stdin, fmt, ap);
}

int fwscanf(struct filc_wf *fp, const int *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = filc_wscan(fp, fmt, ap);
    va_end(ap);
    return r;
}

int wscanf(const int *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = filc_wscan(stdin, fmt, ap);
    va_end(ap);
    return r;
}

static int filc_vswscan(const int *s, const int *fmt, va_list ap)
{
    /* Read the wide source through a one-character unget on a local file
     * is unnecessary: scan the memory directly for %d. */
    int n = 0;
    const int *p = s;

    (void)p[0];
    (void)fmt[0];
    while (*fmt) {
        if (*fmt == '%') {
            fmt++;
            if (*fmt == 'd') {
                int sign = 1, any = 0;
                unsigned u = 0;
                int *out = va_arg(ap, int *);
                while (*p == ' ' || *p == '\t' || *p == '\n')
                    p++;
                if (*p == '+' || *p == '-') {
                    if (*p == '-')
                        sign = -1;
                    p++;
                }
                while (*p >= '0' && *p <= '9') {
                    any = 1;
                    u = u * 10u + (unsigned)(*p - '0');
                    p++;
                }
                if (!any)
                    return n ? n : -1;
                *out = sign < 0 ? (int)(0u - u) : (int)u;
                n++;
                fmt++;
            } else
                return n;
        } else if (*fmt != *p) {
            return n;
        } else {
            fmt++;
            p++;
        }
    }
    return n;
}

int vswscanf(const int *s, const int *fmt, va_list ap)
{
    return filc_vswscan(s, fmt, ap);
}

int swscanf(const int *s, const int *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = filc_vswscan(s, fmt, ap);
    va_end(ap);
    return r;
}

int __isoc99_vfwscanf(struct filc_wf *fp, const int *fmt, va_list ap)
{
    (void)fp->fd;
    return filc_wscan(fp, fmt, ap);
}

int __isoc99_vwscanf(const int *fmt, va_list ap)
{
    return filc_wscan(stdin, fmt, ap);
}

int __isoc99_vswscanf(const int *s, const int *fmt, va_list ap)
{
    return filc_vswscan(s, fmt, ap);
}

int __isoc99_fwscanf(struct filc_wf *fp, const int *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = filc_wscan(fp, fmt, ap);
    va_end(ap);
    return r;
}

int __isoc99_wscanf(const int *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = filc_wscan(stdin, fmt, ap);
    va_end(ap);
    return r;
}

int __isoc99_swscanf(const int *s, const int *fmt, ...)
{
    va_list ap;
    int r;

    va_start(ap, fmt);
    r = filc_vswscan(s, fmt, ap);
    va_end(ap);
    return r;
}

/* Eight bytes, one at a time, so a short pointer slot aborts size=1. */
static int filc_slot(char *const *v)
{
    const unsigned char *b = (const unsigned char *)v;
    int i, n = 0;

    for (i = 0; i < 8; i++)
        n = (n + b[i]) & 255;
    return n;
}

static int filc_argv_ok(char *const *v)
{
    unsigned long i;
    int n = 0;

    if (!v)
        filc_panic("out of bounds");
    for (i = 0;; i++) {
        char *s;

        n += filc_slot(v + i);
        s = v[i];
        if (!s)
            break;
        n += filc_nstr(s);
    }
    return n;
}

static int filc_slash(const char *s)
{
    int i = 0;

    while (s[i]) {
        if (s[i] == '/')
            return 1;
        i++;
    }
    return 0;
}

static const char *filc_env_find(char **env, const char *key)
{
    int klen = filc_nstr(key);
    int i;

    for (i = 0;; i++) {
        char *s;
        int j;

        j = filc_slot((char *const *)(env + i));
        s = env[i];
        if (!s || j == 256)
            return 0;
        for (j = 0; j < klen; j++) {
            if (s[j] != key[j])
                break;
        }
        if (j == klen && s[j] == '=')
            return s + klen + 1;
    }
}

static char **filc_env_pick(char **envp, char **empty)
{
    if (envp)
        return envp;
    envp = filc_env_block();
    if (envp)
        return envp;
    empty[0] = 0;
    return empty;
}

static int filc_exec_at(const char *path, char *const *argv, char **env)
{
    long r;

    r = filc_syscall(59, (long)path, (long)argv, (long)env, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

/* No slash: search PATH. An empty component is the working directory.
 * EACCES is remembered. ENOENT, ENOTDIR, ENODEV, ETIMEDOUT, and ESTALE
 * try the next directory. Anything else stops. */
static int filc_exec_find(const char *file, char *const *argv, char **env)
{
    const char *path;
    const char *p;
    char buf[4096];
    int saw = 0;

    if (file[0] == 0) {
        filc_seterr(2);
        return -1;
    }
    if (filc_slash(file))
        return filc_exec_at(file, argv, env);
    path = 0;
    if (env)
        path = filc_env_find(env, "PATH");
    if (!path || path[0] == 0)
        path = "/usr/bin:/bin";
    p = path;
    for (;;) {
        const char *start = p;
        const char *f;
        int n = 0;
        int len;
        int k;
        long r;

        while (*p && *p != ':')
            p++;
        len = (int)(p - start);
        if (len == 0) {
            buf[n++] = '.';
        } else {
            if (len > 4000) {
                filc_seterr(36);
                return -1;
            }
            for (k = 0; k < len; k++)
                buf[n++] = start[k];
        }
        buf[n++] = '/';
        f = file;
        while (*f) {
            if (n >= 4095) {
                filc_seterr(36);
                return -1;
            }
            buf[n++] = *f++;
        }
        buf[n] = 0;
        r = filc_syscall(59, (long)buf, (long)argv, (long)env, 0, 0, 0);
        if (r >= 0)
            return 0;
        if (r == -13)
            saw = 1;
        else if (r != -2 && r != -20 && r != -19 && r != -110 && r != -116) {
            filc_seterr((int)-r);
            return -1;
        }
        if (*p == ':') {
            p++;
            continue;
        }
        break;
    }
    filc_seterr(saw ? 13 : 2);
    return -1;
}

static int filc_execveat(int dirfd, const char *path, char *const *argv,
    char **env, int flags)
{
    long r;

    r = filc_syscall(322, dirfd, (long)path, (long)argv, (long)env, flags, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

int execve(const char *path, char *const argv[], char *const envp[])
{
    char *empty[1];

    if (filc_nstr(path) < 0)
        return -1;
    if (filc_argv_ok(argv) < 0)
        return -1;
    if (envp && filc_argv_ok(envp) < 0)
        return -1;
    return filc_exec_at(path, argv, filc_env_pick((char **)envp, empty));
}

int execv(const char *path, char *const argv[])
{
    char *empty[1];

    if (filc_nstr(path) < 0)
        return -1;
    if (filc_argv_ok(argv) < 0)
        return -1;
    return filc_exec_at(path, argv, filc_env_pick(0, empty));
}

int execvp(const char *file, char *const argv[])
{
    char *empty[1];

    if (filc_nstr(file) < 0)
        return -1;
    if (filc_argv_ok(argv) < 0)
        return -1;
    return filc_exec_find(file, argv, filc_env_pick(0, empty));
}

int execvpe(const char *file, char *const argv[], char *const envp[])
{
    char *empty[1];

    if (filc_nstr(file) < 0)
        return -1;
    if (filc_argv_ok(argv) < 0)
        return -1;
    if (envp && filc_argv_ok(envp) < 0)
        return -1;
    return filc_exec_find(file, argv, filc_env_pick((char **)envp, empty));
}

int execveat(int dirfd, const char *path, char *const argv[],
    char *const envp[], int flags)
{
    char *empty[1];

    if (filc_nstr(path) < 0)
        return -1;
    if (filc_argv_ok(argv) < 0)
        return -1;
    if (envp && filc_argv_ok(envp) < 0)
        return -1;
    return filc_execveat(dirfd, path, argv, filc_env_pick((char **)envp, empty),
        flags);
}

int fexecve(int fd, char *const argv[], char *const envp[])
{
    char *empty[1];

    if (filc_argv_ok(argv) < 0)
        return -1;
    if (envp && filc_argv_ok(envp) < 0)
        return -1;
    return filc_execveat(fd, "", argv, filc_env_pick((char **)envp, empty),
        0x1000);
}

/* va_arg stays here. A helper would record the wrong argument caps.
 * The list ends at a null pointer. More than 126 strings is E2BIG. */
int execl(const char *path, const char *arg0, ...)
{
    char *argv[128];
    char *empty[1];
    va_list ap;
    const char *s;
    int n = 0;

    if (filc_nstr(path) < 0)
        return -1;
    va_start(ap, arg0);
    s = arg0;
    for (;;) {
        if (n >= 127) {
            va_end(ap);
            filc_seterr(7);
            return -1;
        }
        argv[n++] = (char *)s;
        if (!s)
            break;
        if (filc_nstr(s) < 0) {
            va_end(ap);
            return -1;
        }
        s = va_arg(ap, const char *);
    }
    va_end(ap);
    return filc_exec_at(path, argv, filc_env_pick(0, empty));
}

int execlp(const char *file, const char *arg0, ...)
{
    char *argv[128];
    char *empty[1];
    va_list ap;
    const char *s;
    int n = 0;

    if (filc_nstr(file) < 0)
        return -1;
    va_start(ap, arg0);
    s = arg0;
    for (;;) {
        if (n >= 127) {
            va_end(ap);
            filc_seterr(7);
            return -1;
        }
        argv[n++] = (char *)s;
        if (!s)
            break;
        if (filc_nstr(s) < 0) {
            va_end(ap);
            return -1;
        }
        s = va_arg(ap, const char *);
    }
    va_end(ap);
    return filc_exec_find(file, argv, filc_env_pick(0, empty));
}

int execle(const char *path, const char *arg0, ...)
{
    char *argv[128];
    char *empty[1];
    char **env;
    va_list ap;
    const char *s;
    int n = 0;

    if (filc_nstr(path) < 0)
        return -1;
    va_start(ap, arg0);
    s = arg0;
    for (;;) {
        if (n >= 127) {
            va_end(ap);
            filc_seterr(7);
            return -1;
        }
        argv[n++] = (char *)s;
        if (!s)
            break;
        if (filc_nstr(s) < 0) {
            va_end(ap);
            return -1;
        }
        s = va_arg(ap, const char *);
    }
    env = va_arg(ap, char **);
    va_end(ap);
    if (env && filc_argv_ok(env) < 0)
        return -1;
    return filc_exec_at(path, argv, filc_env_pick(env, empty));
}

static int filc_nz(const void *p, unsigned long n)
{
    const unsigned char *b = p;
    unsigned long i;
    int a = 0;

    for (i = 0; i < n; i++)
        a |= b[i];
    return a;
}

static void filc_spawn_reap(long pid)
{
    int st;
    long wr;

    for (;;) {
        wr = filc_syscall(61, pid, (long)&st, 0, 0, 0, 0);
        if (wr != -4)
            break;
    }
}

/* The child reports an exec failure on a close-on-exec pipe. A successful
 * exec closes that pipe, so the parent reads no bytes. File actions are
 * 80 bytes and attributes are 336. A zero object is the default. */
static int filc_spawn_run(int *pid, const char *path, char *const *argv,
    char **env, int search)
{
    int pfd[2];
    long r, child, n;
    int err;

    pfd[0] = -1;
    pfd[1] = -1;
    r = filc_syscall(22, (long)pfd, 0, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return (int)-r;
    }
    r = filc_syscall(72, pfd[0], 2, 1, 0, 0, 0);
    if (r >= 0)
        r = filc_syscall(72, pfd[1], 2, 1, 0, 0, 0);
    if (r < 0) {
        err = (int)-r;
        filc_syscall(3, pfd[0], 0, 0, 0, 0, 0);
        filc_syscall(3, pfd[1], 0, 0, 0, 0, 0);
        filc_seterr(err);
        return err;
    }
    child = filc_syscall(57, 0, 0, 0, 0, 0, 0);
    if (child < 0) {
        err = (int)-child;
        filc_syscall(3, pfd[0], 0, 0, 0, 0, 0);
        filc_syscall(3, pfd[1], 0, 0, 0, 0, 0);
        filc_seterr(err);
        return err;
    }
    if (child == 0) {
        filc_syscall(3, pfd[0], 0, 0, 0, 0, 0);
        if (search)
            (void)filc_exec_find(path, argv, env);
        else
            (void)filc_exec_at(path, argv, env);
        err = filc_err();
        filc_syscall(1, pfd[1], (long)&err, 4, 0, 0, 0);
        filc_syscall(231, 127, 0, 0, 0, 0, 0);
    }
    filc_syscall(3, pfd[1], 0, 0, 0, 0, 0);
    err = 0;
    for (;;) {
        n = filc_syscall(0, pfd[0], (long)&err, 4, 0, 0, 0);
        if (n != -4)
            break;
    }
    filc_syscall(3, pfd[0], 0, 0, 0, 0, 0);
    if (n < 0) {
        filc_spawn_reap(child);
        filc_seterr((int)-n);
        return (int)-n;
    }
    if (n != 0) {
        filc_spawn_reap(child);
        if (err == 0)
            err = 2;
        filc_seterr(err);
        return err;
    }
    if (pid)
        *pid = (int)child;
    return 0;
}

static int filc_spawn(int *pid, const char *path, const void *fa,
    const void *attr, char *const argv[], char *const envp[], int search)
{
    char *empty[1];
    int sink;

    if (filc_nstr(path) < 0)
        return 2;
    if (filc_argv_ok(argv) < 0)
        return 22;
    if (envp && filc_argv_ok(envp) < 0)
        return 22;
    if (pid) {
        sink = *pid;
        *pid = sink;
    }
    if (fa && filc_nz(fa, 80)) {
        filc_seterr(22);
        return 22;
    }
    if (attr && filc_nz(attr, 336)) {
        filc_seterr(22);
        return 22;
    }
    return filc_spawn_run(pid, path, argv,
        filc_env_pick((char **)envp, empty), search);
}

int posix_spawn(int *pid, const char *path, const void *fa, const void *attr,
    char *const argv[], char *const envp[])
{
    return filc_spawn(pid, path, fa, attr, argv, envp, 0);
}

int posix_spawnp(int *pid, const char *file, const void *fa, const void *attr,
    char *const argv[], char *const envp[])
{
    return filc_spawn(pid, file, fa, attr, argv, envp, 1);
}

void *mmap(void *addr, unsigned long length, int prot, int flags, int fd,
    long offset)
{
    long r;

    r = filc_syscall(9, (long)addr, (long)length, prot, flags, fd, offset);
    if (r < 0) {
        filc_seterr((int)-r);
        return filc_map_publish((void *)-1, 0, 0);
    }
    return filc_map_publish((void *)r, length, prot);
}

void *mmap64(void *addr, unsigned long length, int prot, int flags, int fd,
    long offset)
{
    long r;

    r = filc_syscall(9, (long)addr, (long)length, prot, flags, fd, offset);
    if (r < 0) {
        filc_seterr((int)-r);
        return filc_map_publish((void *)-1, 0, 0);
    }
    return filc_map_publish((void *)r, length, prot);
}

int munmap(void *addr, unsigned long length)
{
    return filc_unmap_map(addr, length);
}

int mprotect(void *addr, unsigned long length, int prot)
{
    return filc_protect_map(addr, length, prot);
}

/* C locale: only A-Z folds. Bytes above 127 stay themselves. */
static int filc_fold(int c)
{
    if (c >= 'A' && c <= 'Z')
        return c + 32;
    return c;
}

static int filc_casecmp(const char *a, const char *b)
{
    if (filc_nstr(a) < 0 || filc_nstr(b) < 0)
        return 0;
    for (;;) {
        unsigned char ca = (unsigned char)*a;
        unsigned char cb = (unsigned char)*b;
        int fa = filc_fold(ca);
        int fb = filc_fold(cb);

        if (fa != fb || ca == 0)
            return fa - fb;
        a++;
        b++;
    }
}

static int filc_ncasecmp(const char *a, const char *b, unsigned long n)
{
    unsigned long i;

    if (n == 0)
        return 0;
    for (i = 0; i < n; i++) {
        unsigned char ca = (unsigned char)a[i];
        unsigned char cb = (unsigned char)b[i];
        int fa = filc_fold(ca);
        int fb = filc_fold(cb);

        if (fa != fb || ca == 0)
            return fa - fb;
    }
    return 0;
}

int strcasecmp(const char *a, const char *b)
{
    return filc_casecmp(a, b);
}

int strncasecmp(const char *a, const char *b, unsigned long n)
{
    return filc_ncasecmp(a, b, n);
}

int strcasecmp_l(const char *a, const char *b, void *loc)
{
    (void)loc;
    return filc_casecmp(a, b);
}

int strncasecmp_l(const char *a, const char *b, unsigned long n, void *loc)
{
    (void)loc;
    return filc_ncasecmp(a, b, n);
}

char *strcasestr(const char *h, const char *n)
{
    if (filc_nstr(n) < 0)
        return 0;
    if (n[0] == 0) {
        if (filc_nstr(h) < 0)
            return 0;
        return (char *)h;
    }
    if (filc_nstr(h) < 0)
        return 0;
    for (;;) {
        unsigned long i;

        if (h[0] == 0)
            return 0;
        i = 0;
        for (;;) {
            unsigned char nc = (unsigned char)n[i];
            unsigned char hc;

            if (nc == 0)
                return (char *)h;
            hc = (unsigned char)h[i];
            if (hc == 0 || filc_fold(hc) != filc_fold(nc))
                break;
            i++;
        }
        h++;
    }
}

static int filc_acc(const unsigned char *p, unsigned long n)
{
    unsigned long i;
    int a = 0;

    for (i = 0; i < n; i++)
        a = (a + p[i]) & 255;
    return a;
}

static int filc_bits(unsigned long long u)
{
    int n = 1;

    if (u == 0)
        return 0;
    while ((u & 1) == 0) {
        u >>= 1;
        n++;
    }
    return n;
}

int ffs(int i)
{
    return filc_bits((unsigned)i);
}

int ffsl(long i)
{
    return filc_bits((unsigned long)i);
}

int ffsll(long long i)
{
    return filc_bits((unsigned long long)i);
}

void *memmem(const void *hay, unsigned long hs, const void *nd, unsigned long ns)
{
    const unsigned char *h = hay;
    const unsigned char *n = nd;
    unsigned long i;

    if (hs && filc_acc(h, hs) == 256)
        return 0;
    if (ns == 0)
        return (void *)hay;
    if (filc_acc(n, ns) == 256)
        return 0;
    if (ns > hs)
        return 0;
    for (i = 0; i + ns <= hs; i++) {
        unsigned long j;

        for (j = 0; j < ns; j++) {
            if (h[i + j] != n[j])
                break;
        }
        if (j == ns)
            return (void *)(h + i);
    }
    return 0;
}

static void filc_rw(void *p, unsigned long n)
{
    char *b = p;
    unsigned long i;
    char sink;

    for (i = 0; i < n; i++) {
        sink = b[i];
        b[i] = sink;
    }
}

static int filc_kname(char *buf)
{
    long r;

    filc_rw(buf, 390);
    r = filc_syscall(63, (long)buf, 0, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

int uname(void *buf)
{
    return filc_kname(buf);
}

int gethostname(char *name, unsigned long len)
{
    char uts[390];
    unsigned long n, i;
    long r;

    r = filc_syscall(63, (long)uts, 0, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    n = 0;
    while (n < 65 && uts[65 + n])
        n++;
    if (n >= len) {
        if (len)
            filc_rw(name, len);
        for (i = 0; i < len; i++)
            name[i] = uts[65 + i];
        filc_seterr(36);
        return -1;
    }
    if (len)
        filc_rw(name, len);
    for (i = 0; i < n + 1; i++)
        name[i] = uts[65 + i];
    return 0;
}

/* The domain is the last 65-byte uname field. A short buffer copies
 * what fits and still returns 0. A length of zero does not touch name. */
int getdomainname(char *name, unsigned long len)
{
    char uts[390];
    unsigned long n, i;
    long r;

    r = filc_syscall(63, (long)uts, 0, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    n = 0;
    while (n < 65 && uts[325 + n])
        n++;
    if (len == 0)
        return 0;
    filc_rw(name, len);
    if (n < len) {
        for (i = 0; i < n + 1; i++)
            name[i] = uts[325 + i];
    } else {
        for (i = 0; i < len; i++)
            name[i] = uts[325 + i];
    }
    return 0;
}

/* A group id is 4 bytes. A size of zero does not touch the list.
 * A negative size is EINVAL. */
int getgroups(int size, void *list)
{
    long r;

    if (size < 0) {
        filc_seterr(22);
        return -1;
    }
    if (size > 0)
        filc_rw(list, (unsigned long)size * 4);
    r = filc_syscall(115, size, (long)list, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return (int)r;
}

struct filc_iov {
    void *base;
    unsigned long len;
};

static long filc_iov_end(long r)
{
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return r;
}

static void filc_iov_touch(const struct filc_iov *v, int n, int writing)
{
    int i;

    if (n < 0)
        filc_panic("out of bounds");
    for (i = 0; i < n; i++) {
        void *base = v[i].base;
        unsigned long len = v[i].len;

        if (len == 0)
            continue;
        if (writing)
            filc_rw(base, len);
        else if (filc_acc(base, len) == 256)
            return;
    }
}

long pread(int fd, void *buf, unsigned long n, long off)
{
    long r;

    if (n)
        filc_rw(buf, n);
    r = filc_syscall(17, fd, (long)buf, (long)n, off, 0, 0);
    return filc_iov_end(r);
}

long pwrite(int fd, const void *buf, unsigned long n, long off)
{
    long r;

    if (n && filc_acc(buf, n) == 256)
        return 0;
    r = filc_syscall(18, fd, (long)buf, (long)n, off, 0, 0);
    return filc_iov_end(r);
}

long pread64(int fd, void *buf, unsigned long n, long off)
{
    long r;

    if (n)
        filc_rw(buf, n);
    r = filc_syscall(17, fd, (long)buf, (long)n, off, 0, 0);
    return filc_iov_end(r);
}

long pwrite64(int fd, const void *buf, unsigned long n, long off)
{
    long r;

    if (n && filc_acc(buf, n) == 256)
        return 0;
    r = filc_syscall(18, fd, (long)buf, (long)n, off, 0, 0);
    return filc_iov_end(r);
}

long readv(int fd, const void *iov, int n)
{
    long r;

    if (n == 0)
        return 0;
    filc_iov_touch(iov, n, 1);
    r = filc_syscall(19, fd, (long)iov, n, 0, 0, 0);
    return filc_iov_end(r);
}

long writev(int fd, const void *iov, int n)
{
    long r;

    if (n == 0)
        return 0;
    filc_iov_touch(iov, n, 0);
    r = filc_syscall(20, fd, (long)iov, n, 0, 0, 0);
    return filc_iov_end(r);
}

long preadv(int fd, const void *iov, int n, long off)
{
    unsigned long u = (unsigned long)off;
    long r;

    if (n == 0)
        return 0;
    filc_iov_touch(iov, n, 1);
    r = filc_syscall(295, fd, (long)iov, n, (long)(u & 0xfffffffful),
        (long)(u >> 32), 0);
    return filc_iov_end(r);
}

long pwritev(int fd, const void *iov, int n, long off)
{
    unsigned long u = (unsigned long)off;
    long r;

    if (n == 0)
        return 0;
    filc_iov_touch(iov, n, 0);
    r = filc_syscall(296, fd, (long)iov, n, (long)(u & 0xfffffffful),
        (long)(u >> 32), 0);
    return filc_iov_end(r);
}

int pipe(int *fds)
{
    long r;

    filc_rw(fds, 8);
    r = filc_syscall(22, (long)fds, 0, 0, 0, 0, 0);
    return (int)filc_iov_end(r);
}

int poll(void *fds, unsigned long nfds, int timeout)
{
    long r;

    if (nfds) {
        if (nfds > (unsigned long)-1 / 8)
            filc_panic("out of bounds");
        filc_rw(fds, nfds * 8);
    }
    r = filc_syscall(7, (long)fds, (long)nfds, timeout, 0, 0, 0);
    return (int)filc_iov_end(r);
}

int select(int nfds, void *rfds, void *wfds, void *efds, void *tv)
{
    long r;

    if (rfds)
        filc_rw(rfds, 128);
    if (wfds)
        filc_rw(wfds, 128);
    if (efds)
        filc_rw(efds, 128);
    if (tv)
        filc_rw(tv, 16);
    r = filc_syscall(23, nfds, (long)rfds, (long)wfds, (long)efds, (long)tv, 0);
    return (int)filc_iov_end(r);
}

struct filc_sigpack {
    const void *ss;
    unsigned long len;
};

int ppoll(void *fds, unsigned long nfds, const void *ts, const void *mask)
{
    long r;

    if (nfds) {
        if (nfds > (unsigned long)-1 / 8)
            filc_panic("out of bounds");
        filc_rw(fds, nfds * 8);
    }
    if (ts && filc_acc(ts, 16) == 256)
        return 0;
    if (mask && filc_acc(mask, 128) == 256)
        return 0;
    r = filc_syscall(271, (long)fds, (long)nfds, (long)ts, (long)mask,
        mask ? 8 : 0, 0);
    return (int)filc_iov_end(r);
}

int pselect(int nfds, void *rfds, void *wfds, void *efds, const void *ts,
    const void *mask)
{
    struct filc_sigpack pk;
    long r;
    long pack;

    if (rfds)
        filc_rw(rfds, 128);
    if (wfds)
        filc_rw(wfds, 128);
    if (efds)
        filc_rw(efds, 128);
    if (ts && filc_acc(ts, 16) == 256)
        return 0;
    if (mask && filc_acc(mask, 128) == 256)
        return 0;
    pack = 0;
    if (mask) {
        pk.ss = mask;
        pk.len = 8;
        pack = (long)&pk;
    }
    r = filc_syscall(270, nfds, (long)rfds, (long)wfds, (long)efds, (long)ts,
        pack);
    return (int)filc_iov_end(r);
}

static int filc_sig_ok(int sig)
{
    if (sig <= 0 || sig > 64) {
        filc_seterr(22);
        return 0;
    }
    return 1;
}

extern void filc_sig_empty(void *set);
extern void filc_sig_fill(void *set);
extern void filc_sig_del(void *set, int sig);

int sigemptyset(void *set)
{
    filc_rw(set, 128);
    filc_sig_empty(set);
    return 0;
}

int sigfillset(void *set)
{
    filc_rw(set, 128);
    filc_sig_fill(set);
    return 0;
}

int sigaddset(void *set, int sig)
{
    unsigned char *b = set;

    filc_rw(set, 128);
    if (!filc_sig_ok(sig))
        return -1;
    b[(sig - 1) / 8] |= (unsigned char)(1u << ((sig - 1) % 8));
    return 0;
}

int sigdelset(void *set, int sig)
{
    filc_rw(set, 128);
    if (!filc_sig_ok(sig))
        return -1;
    filc_sig_del(set, sig);
    return 0;
}

int sigismember(const void *set, int sig)
{
    const unsigned char *b = set;

    if (filc_acc(b, 128) == 256)
        return 0;
    if (!filc_sig_ok(sig))
        return -1;
    return (b[(sig - 1) / 8] >> ((sig - 1) % 8)) & 1;
}

int sigprocmask(int how, const void *set, void *old)
{
    long r;

    if (set && filc_acc(set, 128) == 256)
        return 0;
    if (old)
        filc_rw(old, 128);
    r = filc_syscall(14, how, (long)set, (long)old, 8, 0, 0);
    return (int)filc_iov_end(r);
}

int sigpending(void *set)
{
    long r;

    filc_rw(set, 128);
    r = filc_syscall(127, (long)set, 8, 0, 0, 0, 0);
    return (int)filc_iov_end(r);
}

int sigaltstack(const void *ss, void *old)
{
    long r;

    if (ss && filc_acc(ss, 24) == 256)
        return 0;
    if (old)
        filc_rw(old, 24);
    r = filc_syscall(131, (long)ss, (long)old, 0, 0, 0, 0);
    return (int)filc_iov_end(r);
}

int getitimer(int which, void *cur)
{
    long r;

    filc_rw(cur, 32);
    r = filc_syscall(36, which, (long)cur, 0, 0, 0, 0);
    return (int)filc_iov_end(r);
}

int setitimer(int which, const void *neu, void *old)
{
    long r;

    if (filc_acc(neu, 32) == 256)
        return 0;
    if (old)
        filc_rw(old, 32);
    r = filc_syscall(38, which, (long)neu, (long)old, 0, 0, 0);
    return (int)filc_iov_end(r);
}

static const char *const filc_sig_name[] = {
    0,
    "Hangup",
    "Interrupt",
    "Quit",
    "Illegal instruction",
    "Trace/breakpoint trap",
    "Aborted",
    "Bus error",
    "Floating point exception",
    "Killed",
    "User defined signal 1",
    "Segmentation fault",
    "User defined signal 2",
    "Broken pipe",
    "Alarm clock",
    "Terminated",
};

static char filc_sig_unk[40];

static char *filc_sig_unknown(int sig)
{
    const char *pre = "Unknown signal ";
    char digs[16];
    char *p;
    unsigned u;
    int n;

    p = filc_sig_unk;
    while (*pre)
        *p++ = *pre++;
    n = 0;
    if (sig < 0) {
        *p++ = '-';
        u = sig == -2147483647 - 1 ? 2147483648u : (unsigned)(-sig);
    } else {
        u = (unsigned)sig;
    }
    if (u == 0)
        digs[n++] = '0';
    while (u) {
        digs[n++] = (char)('0' + (u % 10));
        u /= 10;
    }
    while (n > 0)
        *p++ = digs[--n];
    *p = 0;
    return filc_sig_unk;
}

char *strsignal(int sig)
{
    if (sig > 0 && sig < (int)(sizeof filc_sig_name / sizeof filc_sig_name[0])
        && filc_sig_name[sig])
        return (char *)filc_sig_name[sig];
    return filc_sig_unknown(sig);
}

/* Signals 32 and 33 stay reserved, matching the usual Linux libc. */
int __libc_current_sigrtmin(void)
{
    return 34;
}

/* A glibc action is 152 bytes. The kernel record is built in the runtime. */
int sigaction(int sig, const void *act, void *old)
{
    if (act) {
        const unsigned char *u = act;
        unsigned long h = 0;
        int i;

        if (filc_acc(u, 152) == 256)
            return 0;
        for (i = 0; i < 8; i++)
            h |= (unsigned long)u[i] << (8 * i);
        if (h != 0 && h != 1)
            filc_check_func((void *)h, (void *)h);
    }
    if (old)
        filc_rw(old, 152);
    return filc_sig_action(sig, act, old);
}

/* POSIX returns the error number and does not set errno. */
int pthread_sigmask(int how, const void *set, void *old)
{
    long r;

    if (set && filc_acc(set, 128) == 256)
        return 0;
    if (old)
        filc_rw(old, 128);
    r = filc_syscall(14, how, (long)set, (long)old, 8, 0, 0);
    if (r < 0)
        return (int)-r;
    return 0;
}

/* The kernel writes only the bytes it uses. A get clears the rest and
 * returns 0. A parameter is 4 bytes and a time interval is 16. */
int sched_getaffinity(int pid, unsigned long len, void *mask)
{
    unsigned char *b;
    unsigned long i;
    long r;

    if (len) {
        filc_rw(mask, len);
        b = mask;
        for (i = 0; i < len; i++)
            b[i] = 0;
    }
    r = filc_syscall(204, pid, (long)len, (long)mask, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

int sched_setaffinity(int pid, unsigned long len, const void *mask)
{
    long r;

    if (len && filc_acc(mask, len) == 256)
        return 0;
    r = filc_syscall(203, pid, (long)len, (long)mask, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

int sched_getparam(int pid, void *param)
{
    long r;

    filc_rw(param, 4);
    r = filc_syscall(143, pid, (long)param, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

int sched_setparam(int pid, const void *param)
{
    long r;

    if (filc_acc(param, 4) == 256)
        return 0;
    r = filc_syscall(142, pid, (long)param, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

int sched_rr_get_interval(int pid, void *ts)
{
    long r;

    filc_rw(ts, 16);
    r = filc_syscall(148, pid, (long)ts, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

/* A limit is 16 bytes and a usage record is 144. The kernel uses that layout. */
int getrlimit(int resource, void *rlim)
{
    long r;

    filc_rw(rlim, 16);
    r = filc_syscall(97, resource, (long)rlim, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

int setrlimit(int resource, const void *rlim)
{
    long r;

    if (filc_acc(rlim, 16) == 256)
        return 0;
    r = filc_syscall(160, resource, (long)rlim, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

int getrusage(int who, void *usage)
{
    long r;

    filc_rw(usage, 144);
    r = filc_syscall(98, who, (long)usage, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

/* Syscall 318. A length of zero does not touch the buffer. */
long getrandom(void *buf, unsigned long n, unsigned flags)
{
    long r;

    if (n)
        filc_rw(buf, n);
    r = filc_syscall(318, (long)buf, (long)n, (long)flags, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return r;
}

/* At most 256 bytes. A longer request is EIO and does not touch the buffer.
 * A length of zero does not touch the buffer. */
int getentropy(void *buf, unsigned long n)
{
    unsigned long got = 0;

    if (n > 256) {
        filc_seterr(5);
        return -1;
    }
    if (n)
        filc_rw(buf, n);
    while (got < n) {
        unsigned char *p = (unsigned char *)buf + got;
        long r = filc_syscall(318, (long)p, (long)(n - got), 0, 0, 0, 0);

        if (r < 0) {
            if ((int)-r == 4)
                continue;
            filc_seterr((int)-r);
            return -1;
        }
        if (r == 0) {
            filc_seterr(5);
            return -1;
        }
        got += (unsigned long)r;
    }
    return 0;
}

/* Syscall 99. The record is 112 bytes. */
int sysinfo(void *info)
{
    long r;

    filc_rw(info, 112);
    r = filc_syscall(99, (long)info, 0, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

/* Syscall 61. A null status is not touched. The word is 4 bytes. */
int waitpid(int pid, int *status, int options)
{
    long r;

    if (status)
        filc_rw(status, 4);
    r = filc_syscall(61, pid, (long)status, options, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return (int)r;
}

/* P_PID is 1. WEXITED is 4. The record is 128 bytes. A null record
 * is passed through. The kernel writes the signal fields. */
int waitid(int type, int id, void *info, int options)
{
    long r;

    if (info)
        filc_rw(info, 128);
    r = filc_syscall(247, type, id, (long)info, options, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

/* Names match the header enum. An unknown name is not a string. */
static const char *filc_conf_text(int name)
{
    switch (name) {
    case 0:
        return "/bin:/usr/bin";
    case 1:
        return "POSIX_V6_LP64_OFF64";
    case 2:
        return "filtcc 0.3.1";
    case 3:
        return "filtcc 0.3.1";
    case 4:
        return "XBS5_LP64_OFF64";
    case 5:
        return "POSIX_V7_LP64_OFF64";
    case 1004:
    case 1007:
        return "-D_LARGEFILE64_SOURCE";
    case 1108:
    case 1109:
    case 1124:
    case 1125:
    case 1140:
    case 1141:
        return "-m64";
    case 1148:
    case 1149:
        return "POSIXLY_CORRECT=1";
    default:
        break;
    }
    if ((name >= 1000 && name <= 1007) || (name >= 1100 && name <= 1147))
        return "";
    return 0;
}

/* The length counts the terminating NUL. A length of zero does not write. */
unsigned long confstr(int name, char *buf, unsigned long len)
{
    const char *s;
    unsigned long n, i, put;

    if (len)
        filc_rw(buf, len);
    s = filc_conf_text(name);
    if (!s) {
        filc_seterr(22);
        return 0;
    }
    n = 0;
    while (s[n])
        n++;
    n++;
    if (len == 0)
        return n;
    put = n < len ? n : len;
    for (i = 0; i + 1 < put; i++)
        buf[i] = s[i];
    buf[put - 1] = 0;
    return n;
}

static unsigned long filc_dec(unsigned long v, char *d)
{
    char t[20];
    unsigned long i, n, k;

    i = 0;
    if (v == 0)
        t[i++] = '0';
    while (v) {
        t[i++] = (char)('0' + (v % 10));
        v /= 10;
    }
    n = i;
    for (k = 0; k < n; k++)
        d[k] = t[n - 1 - k];
    return n;
}

/* 1 when the uid's name fits, -1 when the name itself is too long, 0 otherwise. */
static int filc_pw_uid(const char *line, unsigned long uid, char *name,
    unsigned long namemax)
{
    unsigned long i, nlen, v;

    i = 0;
    while (line[i] && line[i] != ':')
        i++;
    nlen = i;
    if (!nlen || line[i] != ':')
        return 0;
    i++;
    while (line[i] && line[i] != ':')
        i++;
    if (line[i] != ':')
        return 0;
    i++;
    if (line[i] < '0' || line[i] > '9')
        return 0;
    v = 0;
    while (line[i] >= '0' && line[i] <= '9') {
        v = v * 10 + (unsigned)(line[i] - '0');
        i++;
    }
    if (line[i] != ':' || v != uid)
        return 0;
    if (nlen + 1 > namemax)
        return -1;
    for (i = 0; i < nlen; i++)
        name[i] = line[i];
    name[nlen] = 0;
    return 1;
}

static int filc_pw_lookup(unsigned long uid, char *name, unsigned long namemax)
{
    char chunk[256];
    char line[128];
    unsigned long linelen;
    int skip;
    long fd, r, i, m;

    fd = filc_syscall(2, (long)"/etc/passwd", 0, 0, 0, 0, 0);
    if (fd < 0)
        return 0;
    linelen = 0;
    skip = 0;
    for (;;) {
        r = filc_syscall(0, fd, (long)chunk, 256, 0, 0, 0);
        if (r < 0) {
            filc_syscall(3, fd, 0, 0, 0, 0, 0);
            return 0;
        }
        if (r == 0)
            break;
        for (i = 0; i < r; i++) {
            if (chunk[i] == '\n') {
                if (!skip) {
                    line[linelen] = 0;
                    m = filc_pw_uid(line, uid, name, namemax);
                    if (m) {
                        filc_syscall(3, fd, 0, 0, 0, 0, 0);
                        return (int)m;
                    }
                }
                linelen = 0;
                skip = 0;
            } else if (!skip) {
                if (linelen + 1 >= sizeof line)
                    skip = 1;
                else
                    line[linelen++] = chunk[i];
            }
        }
    }
    filc_syscall(3, fd, 0, 0, 0, 0, 0);
    return 0;
}

/* Returns an errno value. The unset login uid is 4294967295. */
int getlogin_r(char *buf, unsigned long len)
{
    char raw[32];
    char name[64];
    long fd, r, i;
    unsigned long v, nlen;
    int found;

    if (len)
        filc_rw(buf, len);
    fd = filc_syscall(2, (long)"/proc/self/loginuid", 0, 0, 0, 0, 0);
    if (fd >= 0) {
        r = filc_syscall(0, fd, (long)raw, 31, 0, 0, 0);
        filc_syscall(3, fd, 0, 0, 0, 0, 0);
        if (r > 0) {
            v = 0;
            i = 0;
            while (i < r && raw[i] >= '0' && raw[i] <= '9') {
                v = v * 10 + (unsigned)(raw[i] - '0');
                i++;
            }
            if (i > 0 && v != 4294967295ul) {
                found = filc_pw_lookup(v, name, sizeof name);
                if (found < 0) {
                    filc_seterr(34);
                    return 34;
                }
                if (!found) {
                    filc_seterr(2);
                    return 2;
                }
                nlen = 0;
                while (name[nlen])
                    nlen++;
                if (nlen + 1 > len) {
                    filc_seterr(34);
                    return 34;
                }
                for (i = 0; i < (long)nlen; i++)
                    buf[i] = name[i];
                buf[nlen] = 0;
                return 0;
            }
        }
    }
    filc_seterr(25);
    return 25;
}

/* Returns an errno value. A null buffer is EINVAL. A length of zero is ERANGE. */
int ttyname_r(int fd, char *buf, unsigned long len)
{
    unsigned char term[64];
    char path[32];
    char link[256];
    const char *pre = "/proc/self/fd/";
    unsigned long i, nd, n;
    long r;

    if (len)
        filc_rw(buf, len);
    if (!buf) {
        filc_seterr(22);
        return 22;
    }
    if (len == 0) {
        filc_seterr(34);
        return 34;
    }
    r = filc_syscall(16, fd, 0x5401, (long)term, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return (int)-r;
    }
    for (i = 0; i < 14; i++)
        path[i] = pre[i];
    nd = filc_dec((unsigned long)fd, path + 14);
    path[14 + nd] = 0;
    r = filc_syscall(89, (long)path, (long)link, 255, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return (int)-r;
    }
    if (r == 255 || (unsigned long)r + 1 > len) {
        filc_seterr(34);
        return 34;
    }
    n = (unsigned long)r;
    for (i = 0; i < n; i++)
        buf[i] = link[i];
    buf[n] = 0;
    return 0;
}

/* Returns an errno value. The slave number comes from the master. */
int ptsname_r(int fd, char *buf, unsigned long len)
{
    unsigned int pty;
    char num[16];
    const char *pre = "/dev/pts/";
    unsigned long i, nd, n;
    long r;

    if (len)
        filc_rw(buf, len);
    r = filc_syscall(16, fd, 0x80045430L, (long)&pty, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return (int)-r;
    }
    nd = filc_dec(pty, num);
    n = 9 + nd;
    if (n + 1 > len) {
        filc_seterr(34);
        return 34;
    }
    for (i = 0; i < 9; i++)
        buf[i] = pre[i];
    for (i = 0; i < nd; i++)
        buf[9 + i] = num[i];
    buf[n] = 0;
    return 0;
}

/* The C locale encodes one byte. */
unsigned long __ctype_get_mb_cur_max(void)
{
    return 1;
}

int getpid(void)
{
    long r = filc_syscall(39, 0, 0, 0, 0, 0, 0);

    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return (int)r;
}

int getppid(void)
{
    long r = filc_syscall(110, 0, 0, 0, 0, 0, 0);

    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return (int)r;
}

int fork(void)
{
    long r = filc_syscall(57, 0, 0, 0, 0, 0, 0);

    return (int)filc_iov_end(r);
}

int wait(int *status)
{
    long r;

    if (status)
        filc_rw(status, 4);
    r = filc_syscall(61, -1, (long)status, 0, 0, 0, 0);
    return (int)filc_iov_end(r);
}

int kill(int pid, int sig)
{
    long r = filc_syscall(62, pid, sig, 0, 0, 0, 0);

    return (int)filc_iov_end(r);
}

int dup(int fd)
{
    long r = filc_syscall(32, fd, 0, 0, 0, 0, 0);

    return (int)filc_iov_end(r);
}

int dup2(int old, int newfd)
{
    long r = filc_syscall(33, old, newfd, 0, 0, 0, 0);

    return (int)filc_iov_end(r);
}

int dup3(int old, int newfd, int flags)
{
    long r = filc_syscall(292, old, newfd, flags, 0, 0, 0);

    return (int)filc_iov_end(r);
}

int fcntl(int fd, int cmd, long arg)
{
    long r = filc_syscall(72, fd, cmd, arg, 0, 0, 0);

    return (int)filc_iov_end(r);
}

int fcntl64(int fd, int cmd, long arg)
{
    long r = filc_syscall(72, fd, cmd, arg, 0, 0, 0);

    return (int)filc_iov_end(r);
}

int pipe2(int *fds, int flags)
{
    long r;

    filc_rw(fds, 8);
    r = filc_syscall(293, (long)fds, flags, 0, 0, 0, 0);
    return (int)filc_iov_end(r);
}

unsigned sleep(unsigned sec)
{
    long ts[2];
    long rem[2];
    long r;

    if (sec == 0)
        return 0;
    ts[0] = (long)sec;
    ts[1] = 0;
    rem[0] = 0;
    rem[1] = 0;
    r = filc_syscall(35, (long)ts, (long)rem, 0, 0, 0, 0);
    if (r == 0)
        return 0;
    if ((int)-r == 4)
        return (unsigned)rem[0];
    filc_seterr((int)-r);
    return sec;
}

int usleep(unsigned usec)
{
    long ts[2];
    long r;

    if (usec >= 1000000u) {
        filc_seterr(22);
        return -1;
    }
    ts[0] = 0;
    ts[1] = (long)usec * 1000L;
    r = filc_syscall(35, (long)ts, 0, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

int ftruncate(int fd, long length)
{
    long r = filc_syscall(77, fd, length, 0, 0, 0, 0);

    return (int)filc_iov_end(r);
}

int ftruncate64(int fd, long length)
{
    long r = filc_syscall(77, fd, length, 0, 0, 0, 0);

    return (int)filc_iov_end(r);
}

int getuid(void)
{
    return (int)filc_iov_end(filc_syscall(102, 0, 0, 0, 0, 0, 0));
}

int geteuid(void)
{
    return (int)filc_iov_end(filc_syscall(107, 0, 0, 0, 0, 0, 0));
}

int getgid(void)
{
    return (int)filc_iov_end(filc_syscall(104, 0, 0, 0, 0, 0, 0));
}

int getegid(void)
{
    return (int)filc_iov_end(filc_syscall(108, 0, 0, 0, 0, 0, 0));
}

int setpgid(int pid, int pgid)
{
    return (int)filc_iov_end(filc_syscall(109, pid, pgid, 0, 0, 0, 0));
}

int getpgrp(void)
{
    return (int)filc_iov_end(filc_syscall(111, 0, 0, 0, 0, 0, 0));
}

int setsid(void)
{
    return (int)filc_iov_end(filc_syscall(112, 0, 0, 0, 0, 0, 0));
}

/* The parent of the fork exits without destructors. The child is a
 * session. nochdir 0 changes to "/". noclose 0 points 0, 1, and 2 at
 * /dev/null. O_RDWR is 2. */
int daemon(int nochdir, int noclose)
{
    const char *root = "/";
    const char *null = "/dev/null";
    const char *p;
    long r;
    int fd;
    int i;

    r = filc_syscall(57, 0, 0, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    if (r > 0) {
        filc_syscall(231, 0, 0, 0, 0, 0, 0);
        for (;;)
            ;
    }
    r = filc_syscall(112, 0, 0, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    if (!nochdir) {
        p = root;
        while (*p)
            p++;
        r = filc_syscall(80, (long)root, 0, 0, 0, 0, 0);
        if (r < 0) {
            filc_seterr((int)-r);
            return -1;
        }
    }
    if (!noclose) {
        p = null;
        while (*p)
            p++;
        r = filc_syscall(2, (long)null, 2, 0, 0, 0, 0);
        if (r < 0) {
            filc_seterr((int)-r);
            return -1;
        }
        fd = (int)r;
        for (i = 0; i < 3; i++) {
            r = filc_syscall(33, fd, i, 0, 0, 0, 0);
            if (r < 0) {
                filc_seterr((int)-r);
                if (fd > 2)
                    filc_syscall(3, fd, 0, 0, 0, 0, 0);
                return -1;
            }
        }
        if (fd > 2)
            filc_syscall(3, fd, 0, 0, 0, 0, 0);
    }
    return 0;
}

int getpgid(int pid)
{
    return (int)filc_iov_end(filc_syscall(121, pid, 0, 0, 0, 0, 0));
}

int getsid(int pid)
{
    return (int)filc_iov_end(filc_syscall(124, pid, 0, 0, 0, 0, 0));
}

int fsync(int fd)
{
    return (int)filc_iov_end(filc_syscall(74, fd, 0, 0, 0, 0, 0));
}

int fdatasync(int fd)
{
    return (int)filc_iov_end(filc_syscall(75, fd, 0, 0, 0, 0, 0));
}

void sync(void)
{
    filc_syscall(162, 0, 0, 0, 0, 0, 0);
}

int fchown(int fd, unsigned uid, unsigned gid)
{
    return (int)filc_iov_end(filc_syscall(93, fd, (long)uid, (long)gid, 0, 0, 0));
}

int fchdir(int fd)
{
    return (int)filc_iov_end(filc_syscall(81, fd, 0, 0, 0, 0, 0));
}

unsigned alarm(unsigned sec)
{
    long r = filc_syscall(37, sec, 0, 0, 0, 0, 0);

    if (r < 0) {
        filc_seterr((int)-r);
        return 0;
    }
    return (unsigned)r;
}

/* The kernel returns 20 - nice. setpriority takes the unbiased nice.
 * An increment of zero does not call setpriority. A result of -1 clears
 * errno so it is distinct from an error. */
int nice(int inc)
{
    long cur, val;

    cur = filc_syscall(140, 0, 0, 0, 0, 0, 0);
    if (cur < 0) {
        filc_seterr((int)-cur);
        return -1;
    }
    val = 20 - cur;
    if (inc) {
        val += inc;
        if (val > 19)
            val = 19;
        if (val < -20)
            val = -20;
        cur = filc_syscall(141, 0, 0, val, 0, 0, 0);
        if (cur < 0) {
            filc_seterr((int)-cur);
            return -1;
        }
        cur = filc_syscall(140, 0, 0, 0, 0, 0, 0);
        if (cur < 0) {
            filc_seterr((int)-cur);
            return -1;
        }
        val = 20 - cur;
    }
    if (val == -1)
        filc_seterr(0);
    return (int)val;
}

int getpagesize(void)
{
    return (int)filc_page_size();
}

/* Integer auxiliary-vector values recorded at startup. A missing
 * type, and every pointer entry, is ENOENT and returns 0. */
unsigned long getauxval(unsigned long type)
{
    if (!filc_aux_has(type)) {
        filc_seterr(2);
        return 0;
    }
    return filc_aux_get(type);
}

static long filc_rlim_cur(int res, unsigned long *cur)
{
    unsigned long r[2];
    long n;

    r[0] = 0;
    r[1] = 0;
    n = filc_syscall(97, res, (long)r, 0, 0, 0, 0);
    if (n < 0)
        return n;
    *cur = r[0];
    return 0;
}

static unsigned long filc_le8(const unsigned char *b)
{
    unsigned long v = 0;
    int i;

    for (i = 0; i < 8; i++)
        v |= (unsigned long)b[i] << (8 * i);
    return v;
}

/* "0-3,5" style lists from the cpu sysfs files. */
static int filc_cpu_file(const char *path)
{
    char buf[256];
    long fd, n;
    int i, total, a, b, saw;

    fd = filc_syscall(2, (long)path, 0, 0, 0, 0, 0);
    if (fd < 0)
        return -1;
    n = filc_syscall(0, fd, (long)buf, 255, 0, 0, 0);
    filc_syscall(3, fd, 0, 0, 0, 0, 0);
    if (n <= 0)
        return -1;
    buf[n] = 0;
    i = 0;
    total = 0;
    while (i < (int)n && buf[i] && buf[i] != '\n') {
        if (buf[i] < '0' || buf[i] > '9') {
            i++;
            continue;
        }
        a = 0;
        while (i < (int)n && buf[i] >= '0' && buf[i] <= '9')
            a = a * 10 + (buf[i++] - '0');
        b = a;
        if (i < (int)n && buf[i] == '-') {
            i++;
            b = 0;
            saw = 0;
            while (i < (int)n && buf[i] >= '0' && buf[i] <= '9') {
                b = b * 10 + (buf[i++] - '0');
                saw = 1;
            }
            if (!saw)
                b = a;
        }
        if (b >= a)
            total += b - a + 1;
        if (i < (int)n && buf[i] == ',')
            i++;
    }
    return total > 0 ? total : -1;
}

static int filc_cpu_aff(void)
{
    unsigned char mask[128];
    long r, i;
    int n = 0;

    for (i = 0; i < 128; i++)
        mask[i] = 0;
    r = filc_syscall(204, 0, 128, (long)mask, 0, 0, 0);
    if (r <= 0 || r > 128)
        return -1;
    for (i = 0; i < r; i++) {
        unsigned char bit = mask[i];

        while (bit) {
            n += bit & 1;
            bit = (unsigned char)(bit >> 1);
        }
    }
    return n > 0 ? n : -1;
}

static long filc_nproc(int conf)
{
    int n = filc_cpu_file(conf ? "/sys/devices/system/cpu/possible"
                               : "/sys/devices/system/cpu/online");

    if (n < 0)
        n = filc_cpu_aff();
    if (n < 0) {
        filc_seterr(22);
        return -1;
    }
    return n;
}

/* Syscall 99. totalram is at 32, freeram at 40, mem_unit at 104. */
static long filc_rampages(int avail)
{
    unsigned char s[112];
    unsigned long i, ram, page, unit;
    unsigned long long bytes;
    long r;

    for (i = 0; i < 112; i++)
        s[i] = 0;
    r = filc_syscall(99, (long)s, 0, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    ram = filc_le8(s + (avail ? 40 : 32));
    unit = (unsigned long)s[104] | ((unsigned long)s[105] << 8) |
        ((unsigned long)s[106] << 16) | ((unsigned long)s[107] << 24);
    if (!unit)
        unit = 1;
    page = filc_page_size();
    if (!page)
        page = 4096;
    if ((unsigned long long)ram > ~(unsigned long long)0 / unit)
        return -1;
    bytes = (unsigned long long)ram * unit;
    if (!bytes)
        return -1;
    return (long)(bytes / page);
}

static long filc_rlim_as_long(int res)
{
    unsigned long cur;
    long n = filc_rlim_cur(res, &cur);

    if (n < 0) {
        filc_seterr((int)-n);
        return -1;
    }
    if (cur > 9223372036854775807ul)
        return 9223372036854775807L;
    return (long)cur;
}

/* Names are the glibc confname numbers. An unknown name is EINVAL.
 * A known name leaves errno alone. */
long sysconf(int name)
{
    unsigned long cur;
    long n;

    switch (name) {
    case 0:
        n = filc_rlim_cur(3, &cur);
        if (n < 0) {
            filc_seterr((int)-n);
            return -1;
        }
        if (cur != ~(unsigned long)0 && cur / 4 > 131072ul)
            return (long)(cur / 4);
        return 131072;
    case 1:
        return filc_rlim_as_long(6);
    case 2:
        return 100;
    case 4:
        return filc_rlim_as_long(7);
    case 7:
        return 1;
    case 29:
        return 200809L;
    case 30:
        return (long)filc_page_size();
    case 83:
        return filc_nproc(1);
    case 84:
        return filc_nproc(0);
    case 85:
        return filc_rampages(0);
    case 86:
        return filc_rampages(1);
    case 87:
        return 32;
    case 101:
        return 8;
    case 104:
        return 2147483647L;
    case 109:
        return 20;
    default:
        filc_seterr(22);
        return -1;
    }
}

int isatty(int fd)
{
    unsigned char term[64];
    long r = filc_syscall(16, fd, 0x5401, (long)term, 0, 0, 0);

    if (r < 0) {
        filc_seterr((int)-r);
        return 0;
    }
    return 1;
}

static char filc_tty_buf[256];

/* Same ioctl and /proc/self/fd readlink as ttyname_r. The pointer form
 * returns a static buffer and sets errno. It does not call ttyname_r. */
char *ttyname(int fd)
{
    unsigned char term[64];
    char path[32];
    char link[256];
    const char *pre = "/proc/self/fd/";
    unsigned long i, nd, n;
    long r;

    r = filc_syscall(16, fd, 0x5401, (long)term, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        filc_set_ret(0);
        return 0;
    }
    for (i = 0; i < 14; i++)
        path[i] = pre[i];
    nd = filc_dec((unsigned long)fd, path + 14);
    path[14 + nd] = 0;
    r = filc_syscall(89, (long)path, (long)link, 255, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        filc_set_ret(0);
        return 0;
    }
    if (r == 255) {
        filc_seterr(34);
        filc_set_ret(0);
        return 0;
    }
    n = (unsigned long)r;
    for (i = 0; i < n; i++)
        filc_tty_buf[i] = link[i];
    filc_tty_buf[n] = 0;
    return filc_tty_buf;
}

/* O_WRONLY|O_CREAT|O_TRUNC is 0x241. A null path panics on the load. */
int creat(const char *path, unsigned mode)
{
    const char *s = path;

    while (*s)
        s++;
    return (int)filc_iov_end(filc_syscall(2, (long)path, 0x241, (long)mode,
        0, 0, 0));
}

/* TIME_UTC is 1. Any other base leaves the pointer and errno alone.
 * CLOCK_REALTIME is syscall 228 with clk 0. Do not call clock_gettime. */
int timespec_get(void *ts, int base)
{
    struct { long sec; long nsec; } t;
    long r;

    if (base != 1)
        return 0;
    filc_touch(ts, 16);
    r = filc_syscall(228, 0, (long)&t, 0, 0, 0, 0);
    if (r < 0)
        return 0;
    ((long *)ts)[0] = t.sec;
    ((long *)ts)[1] = t.nsec;
    return 1;
}

static unsigned short filc_swap16(unsigned short x)
{
    return (unsigned short)((x << 8) | (x >> 8));
}

static unsigned filc_swap32(unsigned x)
{
    return (x << 24) | ((x << 8) & 0x00ff0000u) | ((x >> 8) & 0x0000ff00u)
        | (x >> 24);
}

unsigned short htons(unsigned short x)
{
    return filc_swap16(x);
}

unsigned short ntohs(unsigned short x)
{
    return filc_swap16(x);
}

unsigned htonl(unsigned x)
{
    return filc_swap32(x);
}

unsigned ntohl(unsigned x)
{
    return filc_swap32(x);
}

static char filc_cterm[] = "/dev/tty";

/* The caller buffer, when present, is 9 bytes: "/dev/tty" and a NUL. */
char *ctermid(char *s)
{
    int i;

    if (!s)
        return filc_cterm;
    for (i = 0; i < 9; i++)
        s[i] = filc_cterm[i];
    return s;
}

int syncfs(int fd)
{
    return (int)filc_iov_end(filc_syscall(306, fd, 0, 0, 0, 0, 0));
}

static unsigned filc_mk_state;

/* The last six characters must be X. A bad template becomes empty and
 * errno is 22. A name that is not already present is left in place. */
char *mktemp(char *template)
{
    static const char letters[] =
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    unsigned long n = 0;
    unsigned long i;
    unsigned state;
    int try;

    while (template[n])
        n++;
    if (n < 6) {
        filc_seterr(22);
        template[0] = 0;
        return template;
    }
    for (i = 0; i < 6; i++) {
        if (template[n - 6 + i] != 'X') {
            filc_seterr(22);
            template[0] = 0;
            return template;
        }
    }
    state = filc_mk_state;
    if (!state)
        state = (unsigned)filc_syscall(39, 0, 0, 0, 0, 0, 0);
    for (try = 0; try < 100; try++) {
        for (i = 0; i < 6; i++) {
            state = state * 1103515245u + 12345u;
            template[n - 6 + i] = letters[(state >> 16) % 62];
        }
        if (filc_syscall(21, (long)template, 0, 0, 0, 0, 0) < 0)
            break;
    }
    filc_mk_state = state;
    if (try == 100) {
        filc_seterr(17);
        template[0] = 0;
    }
    return template;
}

int rand_r(unsigned *seed)
{
    unsigned s = *seed;

    s = s * 1103515245u + 12345u;
    *seed = s;
    return (int)((s >> 16) & 0x7fffu);
}

/* POSIX 48-bit generator. a is 0x5DEECE66D and c is 0xB.
 * The initial state matches srand48(1). */
static unsigned long long filc_r48 = (1ull << 16) | 0x330eull;

static unsigned long long filc_r48_step(unsigned long long x)
{
    return (0x5deece66dull * x + 0xbull) & 0xffffffffffffull;
}

static unsigned long long filc_r48_load(const unsigned short *x)
{
    unsigned short a = x[0];
    unsigned short b = x[1];
    unsigned short c = x[2];

    return (unsigned long long)a | ((unsigned long long)b << 16)
        | ((unsigned long long)c << 32);
}

static void filc_r48_store(unsigned short *x, unsigned long long v)
{
    x[0] = (unsigned short)v;
    x[1] = (unsigned short)(v >> 16);
    x[2] = (unsigned short)(v >> 32);
}

static long filc_r48_signed(unsigned long long v)
{
    unsigned long u = (unsigned long)(v >> 16) & 0xfffffffful;

    if (u >= 0x80000000ul)
        return (long)u - 4294967296L;
    return (long)u;
}

/* Split the 48-bit value so the conversion is from a signed long. */
static double filc_r48_real(unsigned long long v)
{
    long hi = (long)(v >> 32);
    long lo = (long)(v & 0xffffffffull);

    return ((double)hi * (double)(1L << 32) + (double)lo) / (double)(1L << 48);
}

void srand48(long seed)
{
    filc_r48 = ((unsigned long long)(unsigned)seed << 16) | 0x330eull;
}

static unsigned short filc_r48_old[3];

unsigned short *seed48(unsigned short *seed)
{
    filc_r48_store(filc_r48_old, filc_r48);
    filc_r48 = filc_r48_load(seed);
    return filc_r48_old;
}

long lrand48(void)
{
    filc_r48 = filc_r48_step(filc_r48);
    return (long)(filc_r48 >> 17);
}

long mrand48(void)
{
    filc_r48 = filc_r48_step(filc_r48);
    return filc_r48_signed(filc_r48);
}

long nrand48(unsigned short *x)
{
    unsigned long long v = filc_r48_step(filc_r48_load(x));

    filc_r48_store(x, v);
    return (long)(v >> 17);
}

long jrand48(unsigned short *x)
{
    unsigned long long v = filc_r48_step(filc_r48_load(x));

    filc_r48_store(x, v);
    return filc_r48_signed(v);
}

double drand48(void)
{
    filc_r48 = filc_r48_step(filc_r48);
    return filc_r48_real(filc_r48);
}

double erand48(unsigned short *x)
{
    unsigned long long v = filc_r48_step(filc_r48_load(x));

    filc_r48_store(x, v);
    return filc_r48_real(v);
}

static void (*filc_qexit[32])(void);
static int filc_nq;

int at_quick_exit(void (*fn)(void))
{
    if (!fn)
        return -1;
    filc_check_func(fn, fn);
    if (filc_nq >= 32)
        return -1;
    filc_qexit[filc_nq++] = fn;
    return 0;
}

void quick_exit(int code)
{
    while (filc_nq > 0) {
        void (*fn)(void) = filc_qexit[--filc_nq];

        if (fn)
            fn();
    }
    filc_syscall(231, code, 0, 0, 0, 0, 0);
    for (;;)
        ;
}

extern int filc_on_exit_add(void (*fn)(int, void *), void *arg);

int on_exit(void (*fn)(int, void *), void *arg)
{
    if (!fn)
        return -1;
    filc_check_func(fn, fn);
    return filc_on_exit_add(fn, arg);
}

extern int filc_env_clear(void);

int clearenv(void)
{
    return filc_env_clear();
}

int gettid(void)
{
    return (int)filc_iov_end(filc_syscall(186, 0, 0, 0, 0, 0, 0));
}

int sched_yield(void)
{
    return (int)filc_iov_end(filc_syscall(24, 0, 0, 0, 0, 0, 0));
}

/* Same 20-bias as nice. A result of -1 clears errno. */
int getpriority(int which, unsigned who)
{
    long r = filc_syscall(140, which, (long)who, 0, 0, 0, 0);
    long val;

    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    val = 20 - r;
    if (val == -1)
        filc_seterr(0);
    return (int)val;
}

int setpriority(int which, unsigned who, int prio)
{
    return (int)filc_iov_end(filc_syscall(141, which, (long)who, prio, 0, 0, 0));
}

int timespec_getres(void *ts, int base)
{
    struct { long sec; long nsec; } t;
    long r;

    if (base != 1)
        return 0;
    filc_touch(ts, 16);
    r = filc_syscall(229, 0, (long)&t, 0, 0, 0, 0);
    if (r < 0)
        return 0;
    ((long *)ts)[0] = t.sec;
    ((long *)ts)[1] = t.nsec;
    return 1;
}

int posix_fadvise(int fd, long offset, long len, int advice)
{
    long r = filc_syscall(221, fd, offset, len, advice, 0, 0);

    if (r < 0)
        return (int)-r;
    return 0;
}

int posix_fallocate(int fd, long offset, long len)
{
    long r;

    if (offset < 0 || len < 0)
        return 22;
    r = filc_syscall(285, fd, 0, offset, len, 0, 0);
    if (r < 0)
        return (int)-r;
    return 0;
}

long copy_file_range(int in, long *off_in, int out, long *off_out,
    unsigned long len, unsigned flags)
{
    if (flags) {
        filc_seterr(22);
        return -1;
    }
    if (off_in)
        filc_touch(off_in, 8);
    if (off_out)
        filc_touch(off_out, 8);
    return filc_iov_end(filc_syscall(326, in, off_in ? (long)off_in : 0, out,
        off_out ? (long)off_out : 0, (long)len, 0));
}

void closefrom(int low)
{
    if (low < 0) {
        filc_seterr(22);
        return;
    }
    filc_syscall(436, low, (long)(unsigned)-1, 0, 0, 0, 0);
}

struct filc_flock {
    short type;
    short whence;
    long start;
    long len;
    int pid;
};

typedef char filc_flock_ok[(sizeof(struct filc_flock) == 32) ? 1 : -1];

int lockf(int fd, int cmd, long len)
{
    struct filc_flock fl;
    long r;
    int op;
    short type;

    if (cmd == 1)
        op = 7;
    else if (cmd == 2 || cmd == 0)
        op = 6;
    else if (cmd == 3)
        op = 5;
    else {
        filc_seterr(22);
        return -1;
    }
    type = (cmd == 0) ? 2 : 1;
    fl.type = type;
    fl.whence = 0;
    fl.start = 0;
    fl.len = len;
    fl.pid = 0;
    r = filc_syscall(72, fd, op, (long)&fl, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    if (cmd == 3 && fl.type != 2) {
        filc_seterr(11);
        return -1;
    }
    return 0;
}

char *tempnam(const char *dir, const char *pfx)
{
    static const char letters[] =
        "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    char buf[128];
    const char *base;
    const char *env;
    char *out;
    unsigned long i, n, k;
    unsigned state;
    int try;

    env = filc_env_lookup("TMPDIR");
    if (env && env[0])
        base = env;
    else if (dir && dir[0])
        base = dir;
    else
        base = "/tmp";
    n = 0;
    while (base[n] && n < 80) {
        buf[n] = base[n];
        n++;
    }
    if (!n || n >= 80 || base[n]) {
        filc_seterr(22);
        filc_set_ret(0);
        return 0;
    }
    if (buf[n - 1] != '/')
        buf[n++] = '/';
    if (pfx) {
        k = 0;
        while (pfx[k] && k < 5) {
            buf[n++] = pfx[k];
            k++;
        }
    }
    for (i = 0; i < 6; i++)
        buf[n++] = 'X';
    buf[n] = 0;
    state = (unsigned)filc_syscall(39, 0, 0, 0, 0, 0, 0);
    for (try = 0; try < 100; try++) {
        for (i = 0; i < 6; i++) {
            state = state * 1103515245u + 12345u;
            buf[n - 6 + i] = letters[(state >> 16) % 62];
        }
        if (filc_syscall(21, (long)buf, 0, 0, 0, 0, 0) < 0)
            break;
    }
    if (try == 100) {
        filc_seterr(17);
        filc_set_ret(0);
        return 0;
    }
    out = filc_malloc(n + 1);
    if (!out) {
        filc_seterr(12);
        filc_set_ret(0);
        return 0;
    }
    for (i = 0; i <= n; i++)
        out[i] = buf[i];
    return out;
}

int socket(int domain, int type, int protocol)
{
    long r = filc_syscall(41, domain, type, protocol, 0, 0, 0);

    return (int)filc_iov_end(r);
}

int socketpair(int domain, int type, int protocol, int *sv)
{
    long r;

    filc_rw(sv, 8);
    r = filc_syscall(53, domain, type, protocol, (long)sv, 0, 0);
    return (int)filc_iov_end(r);
}

int bind(int fd, const void *addr, unsigned int len)
{
    long r;

    if (len && filc_acc(addr, len) == 256)
        return -1;
    r = filc_syscall(49, fd, (long)addr, (long)len, 0, 0, 0);
    return (int)filc_iov_end(r);
}

int listen(int fd, int backlog)
{
    long r = filc_syscall(50, fd, backlog, 0, 0, 0, 0);

    return (int)filc_iov_end(r);
}

static int filc_accept(int fd, void *addr, unsigned int *addrlen, int flags,
    int use_flags)
{
    unsigned int n = 0;
    long r;

    if (addr || addrlen) {
        if (!addr || !addrlen)
            filc_panic("null capability");
        filc_rw(addrlen, 4);
        n = *addrlen;
        if (n)
            filc_rw(addr, n);
    }
    if (use_flags)
        r = filc_syscall(288, fd, (long)addr, (long)addrlen, flags, 0, 0);
    else
        r = filc_syscall(43, fd, (long)addr, (long)addrlen, 0, 0, 0);
    return (int)filc_iov_end(r);
}

int accept(int fd, void *addr, unsigned int *addrlen)
{
    return filc_accept(fd, addr, addrlen, 0, 0);
}

int accept4(int fd, void *addr, unsigned int *addrlen, int flags)
{
    return filc_accept(fd, addr, addrlen, flags, 1);
}

int connect(int fd, const void *addr, unsigned int len)
{
    long r;

    if (len && filc_acc(addr, len) == 256)
        return -1;
    r = filc_syscall(42, fd, (long)addr, (long)len, 0, 0, 0);
    return (int)filc_iov_end(r);
}

static long filc_sendto(int fd, const void *buf, unsigned long n, int flags,
    const void *addr, unsigned int len)
{
    long r;

    if (n && filc_acc(buf, n) == 256)
        return -1;
    if (len && filc_acc(addr, len) == 256)
        return -1;
    r = filc_syscall(44, fd, (long)buf, (long)n, flags, (long)addr, (long)len);
    return filc_iov_end(r);
}

long sendto(int fd, const void *buf, unsigned long n, int flags,
    const void *addr, unsigned int len)
{
    return filc_sendto(fd, buf, n, flags, addr, len);
}

long send(int fd, const void *buf, unsigned long n, int flags)
{
    return filc_sendto(fd, buf, n, flags, 0, 0);
}

static long filc_recvfrom(int fd, void *buf, unsigned long n, int flags,
    void *addr, unsigned int *addrlen)
{
    unsigned int al = 0;
    long r;

    if (n)
        filc_rw(buf, n);
    if (addr || addrlen) {
        if (!addr || !addrlen)
            filc_panic("null capability");
        filc_rw(addrlen, 4);
        al = *addrlen;
        if (al)
            filc_rw(addr, al);
    }
    r = filc_syscall(45, fd, (long)buf, (long)n, flags, (long)addr,
        (long)addrlen);
    return filc_iov_end(r);
}

long recvfrom(int fd, void *buf, unsigned long n, int flags, void *addr,
    unsigned int *addrlen)
{
    return filc_recvfrom(fd, buf, n, flags, addr, addrlen);
}

long recv(int fd, void *buf, unsigned long n, int flags)
{
    return filc_recvfrom(fd, buf, n, flags, 0, 0);
}

struct filc_msg {
    void *name;
    unsigned int namelen;
    int pad;
    struct filc_iov *iov;
    unsigned long iovlen;
    void *control;
    unsigned long controllen;
    int flags;
};

typedef char filc_msg_sz[(sizeof(struct filc_msg) == 56) ? 1 : -1];

static void filc_msg_touch(void *msg, int writing)
{
    struct filc_msg *m = msg;
    unsigned long n;

    filc_rw(msg, 56);
    if (m->name && m->namelen && filc_acc(m->name, m->namelen) == 256)
        return;
    n = m->iovlen;
    if (n > 1024)
        filc_panic("out of bounds");
    if (n)
        filc_iov_touch(m->iov, (int)n, writing);
    if (m->control && m->controllen) {
        if (writing)
            filc_rw(m->control, m->controllen);
        else if (filc_acc(m->control, m->controllen) == 256)
            return;
    }
}

long sendmsg(int fd, const void *msg, int flags)
{
    long r;

    filc_msg_touch((void *)msg, 0);
    r = filc_syscall(46, fd, (long)msg, flags, 0, 0, 0);
    return filc_iov_end(r);
}

long recvmsg(int fd, void *msg, int flags)
{
    long r;

    filc_msg_touch(msg, 1);
    r = filc_syscall(47, fd, (long)msg, flags, 0, 0, 0);
    return filc_iov_end(r);
}

struct filc_dirent {
    unsigned long ino;
    long off;
    unsigned short reclen;
    unsigned char type;
    char name[256];
};

typedef char filc_dirent_sz[(sizeof(struct filc_dirent) == 280) ? 1 : -1];

struct filc_dir {
    int fd;
    int at;
    int len;
    long tell;
    struct filc_dirent ent;
    unsigned char buf[2048];
};

int dirfd(void *dir)
{
    struct filc_dir *d = dir;

    return d->fd;
}

static void filc_cstr(const char *s)
{
    while (*s)
        s++;
}

/* Kernel statfs. 120 bytes, same layout as the path helpers. */
struct filc_pcfs {
    long f_type;
    long f_bsize;
    unsigned long f_blocks;
    unsigned long f_bfree;
    unsigned long f_bavail;
    unsigned long f_files;
    unsigned long f_ffree;
    unsigned f_fsid0;
    unsigned f_fsid1;
    long f_namelen;
    long f_frsize;
    long f_flags;
    long spare[4];
};

typedef char filc_pcfs_ok[(sizeof(struct filc_pcfs) == 120) ? 1 : -1];

static long filc_pc_stat(int fd, const char *path, int use_fd,
    struct filc_pcfs *k)
{
    unsigned char *b = (unsigned char *)k;
    unsigned long i;
    long r;

    for (i = 0; i < sizeof *k; i++)
        b[i] = 0;
    if (use_fd)
        r = filc_syscall(138, fd, (long)k, 0, 0, 0, 0);
    else
        r = filc_syscall(137, (long)path, (long)k, 0, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

static long filc_pc_value(struct filc_pcfs *k, int name)
{
    long unit = k->f_frsize > 0 ? k->f_frsize : k->f_bsize;

    switch (name) {
    case 3:
        if (k->f_namelen <= 0)
            return -1;
        return k->f_namelen;
    case 4:
        return 4096;
    case 5:
        return 4096;
    case 6:
        return 1;
    case 7:
        return 1;
    case 13:
        return 64;
    case 17:
    case 18:
        if (unit <= 0)
            return -1;
        return unit;
    case 20:
        return 1;
    default:
        filc_seterr(22);
        return -1;
    }
}

long pathconf(const char *path, int name)
{
    struct filc_pcfs k;

    filc_cstr(path);
    if (filc_pc_stat(0, path, 0, &k) < 0)
        return -1;
    return filc_pc_value(&k, name);
}

long fpathconf(int fd, int name)
{
    struct filc_pcfs k;

    if (filc_pc_stat(fd, 0, 1, &k) < 0)
        return -1;
    return filc_pc_value(&k, name);
}

static void *filc_dir_open(int fd)
{
    struct filc_dir *d;

    d = filc_malloc(sizeof *d);
    if (!d) {
        filc_syscall(3, fd, 0, 0, 0, 0, 0);
        filc_seterr(12);
        filc_set_ret(0);
        return 0;
    }
    d->fd = fd;
    d->at = 0;
    d->len = 0;
    d->tell = 0;
    return d;
}

void *opendir(const char *path)
{
    long fd;

    filc_cstr(path);
    fd = filc_syscall(257, -100, (long)path, 0x90000, 0, 0, 0);
    if (fd < 0) {
        filc_seterr((int)-fd);
        filc_set_ret(0);
        return 0;
    }
    return filc_dir_open((int)fd);
}

void *fdopendir(int fd)
{
    if (fd < 0) {
        filc_seterr(9);
        filc_set_ret(0);
        return 0;
    }
    return filc_dir_open(fd);
}

static int filc_dir_fill(struct filc_dir *d)
{
    long r;

    if (d->at < d->len)
        return 1;
    r = filc_syscall(217, d->fd, (long)d->buf, (long)sizeof d->buf, 0, 0, 0);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    if (r == 0) {
        d->at = 0;
        d->len = 0;
        return 0;
    }
    d->at = 0;
    d->len = (int)r;
    return 1;
}

static void *filc_dir_read(struct filc_dir *d)
{
    unsigned char *e;
    unsigned short reclen;
    unsigned long n;
    int fill;

    for (;;) {
        fill = filc_dir_fill(d);
        if (fill <= 0)
            return 0;
        if (d->at < 0 || d->len - d->at < 19)
            return 0;
        e = d->buf + d->at;
        reclen = (unsigned short)(e[16] | (e[17] << 8));
        if (reclen < 19 || d->at > d->len - reclen)
            return 0;
        d->ent.ino = (unsigned long)e[0] | ((unsigned long)e[1] << 8) |
            ((unsigned long)e[2] << 16) | ((unsigned long)e[3] << 24) |
            ((unsigned long)e[4] << 32) | ((unsigned long)e[5] << 40) |
            ((unsigned long)e[6] << 48) | ((unsigned long)e[7] << 56);
        d->ent.off = (long)((unsigned long)e[8] | ((unsigned long)e[9] << 8) |
            ((unsigned long)e[10] << 16) | ((unsigned long)e[11] << 24) |
            ((unsigned long)e[12] << 32) | ((unsigned long)e[13] << 40) |
            ((unsigned long)e[14] << 48) | ((unsigned long)e[15] << 56));
        d->ent.reclen = reclen;
        d->ent.type = e[18];
        n = 0;
        while (19 + n < reclen && e[19 + n] && n < 255) {
            d->ent.name[n] = (char)e[19 + n];
            n++;
        }
        d->ent.name[n] = 0;
        d->at += reclen;
        d->tell = d->ent.off;
        return &d->ent;
    }
}

void *readdir(void *dir)
{
    void *ent;

    if (!dir)
        filc_panic("null capability");
    ent = filc_dir_read(dir);
    if (!ent)
        filc_set_ret(0);
    return ent;
}

void *readdir64(void *dir)
{
    void *ent;

    if (!dir)
        filc_panic("null capability");
    ent = filc_dir_read(dir);
    if (!ent)
        filc_set_ret(0);
    return ent;
}

static void filc_dirent_copy(struct filc_dirent *d, struct filc_dirent *s)
{
    unsigned long i;
    unsigned char *dd = (unsigned char *)d;
    unsigned char *ss = (unsigned char *)s;

    for (i = 0; i < sizeof *d; i++)
        dd[i] = ss[i];
}

int readdir_r(void *dir, void *ent, void **res)
{
    struct filc_dirent *got;

    if (!dir || !ent || !res)
        filc_panic("null capability");
    filc_rw(ent, sizeof(struct filc_dirent));
    filc_rw(res, 8);
    got = filc_dir_read(dir);
    if (!got) {
        *res = 0;
        return 0;
    }
    filc_dirent_copy(ent, got);
    *res = ent;
    return 0;
}

static int filc_dir_close(void *dir)
{
    struct filc_dir *d = dir;
    long r;

    if (!dir)
        filc_panic("null capability");
    r = filc_syscall(3, d->fd, 0, 0, 0, 0, 0);
    filc_free(dir, dir);
    if (r < 0) {
        filc_seterr((int)-r);
        return -1;
    }
    return 0;
}

int closedir(void *dir)
{
    return filc_dir_close(dir);
}

static void filc_seekdir(void *dir, long loc)
{
    struct filc_dir *d = dir;

    if (!dir)
        filc_panic("null capability");
    filc_syscall(8, d->fd, loc, 0, 0, 0, 0);
    d->at = 0;
    d->len = 0;
    d->tell = loc;
}

void seekdir(void *dir, long loc)
{
    filc_seekdir(dir, loc);
}

long telldir(void *dir)
{
    struct filc_dir *d = dir;

    if (!dir)
        filc_panic("null capability");
    return d->tell;
}

void rewinddir(void *dir)
{
    filc_seekdir(dir, 0);
}

static int filc_scan_at(int dirfd, const char *path, void *namelist,
    void *filter, void *compar)
{
    void *dir;
    struct filc_dirent *ent, *copy;
    void **slots = 0;
    unsigned long n = 0, cap = 0, i, j;
    int (*ok)(const void *) = filter;
    int (*cmp)(const void *const *, const void *const *) = compar;
    long fd;

    filc_cstr(path);
    filc_rw(namelist, 8);
    if (ok)
        filc_check_func(ok, ok);
    if (cmp)
        filc_check_func(cmp, cmp);
    fd = filc_syscall(257, dirfd, (long)path, 0x90000, 0, 0, 0);
    if (fd < 0) {
        filc_seterr((int)-fd);
        return -1;
    }
    dir = filc_dir_open((int)fd);
    if (!dir)
        return -1;
    for (;;) {
        ent = filc_dir_read(dir);
        if (!ent)
            break;
        if (ok && !ok(ent))
            continue;
        if (n == cap) {
            unsigned long ncap = cap ? cap * 2 : 8;
            void **ns = filc_malloc(ncap * sizeof(void *));
            if (!ns) {
                for (i = 0; i < n; i++)
                    filc_free(slots[i], slots[i]);
                filc_free(slots, slots);
                filc_dir_close(dir);
                filc_seterr(12);
                return -1;
            }
            for (i = 0; i < n; i++)
                ns[i] = slots[i];
            filc_free(slots, slots);
            slots = ns;
            cap = ncap;
        }
        copy = filc_malloc(sizeof *copy);
        if (!copy) {
            for (i = 0; i < n; i++)
                filc_free(slots[i], slots[i]);
            filc_free(slots, slots);
            filc_dir_close(dir);
            filc_seterr(12);
            return -1;
        }
        filc_dirent_copy(copy, ent);
        slots[n++] = copy;
    }
    filc_dir_close(dir);
    if (cmp) {
        for (i = 1; i < n; i++) {
            void *key = slots[i];

            j = i;
            while (j > 0 && cmp((const void *const *)&slots[j - 1],
                    (const void *const *)&key) > 0) {
                slots[j] = slots[j - 1];
                j--;
            }
            slots[j] = key;
        }
    }
    *(void ***)namelist = slots;
    return (int)n;
}

int scandir(const char *path, void *namelist, void *filter, void *compar)
{
    return filc_scan_at(-100, path, namelist, filter, compar);
}

int scandirat(int dirfd, const char *path, void *namelist, void *filter,
    void *compar)
{
    return filc_scan_at(dirfd, path, namelist, filter, compar);
}

static int filc_vdig(const unsigned char *s)
{
    int n = 0;

    while (s[n] >= '0' && s[n] <= '9')
        n++;
    return n;
}

static int filc_vzero(const unsigned char *s)
{
    int n = 0;

    while (s[n] == '0')
        n++;
    return n;
}

/* Same digit order as strverscmp. The name starts 19 bytes into a dirent. */
static int filc_vscmp(const unsigned char *p, const unsigned char *q)
{
    int state = 0;
    int da, db, la, lb;

    while (*p && *p == *q) {
        if (*p >= '0' && *p <= '9') {
            if (*p == '0' && state != 2)
                state = 1;
            else
                state = 2;
        } else
            state = 0;
        p++;
        q++;
    }
    da = *p >= '0' && *p <= '9';
    db = *q >= '0' && *q <= '9';
    if (state == 0 && da && db) {
        if ((*p == '0') != (*q == '0'))
            return (int)*p - (int)*q;
        la = filc_vdig(p);
        lb = filc_vdig(q);
        if (la != lb)
            return la < lb ? -1 : 1;
        return (int)*p - (int)*q;
    }
    if (state == 2 && (da || db)) {
        la = filc_vdig(p);
        lb = filc_vdig(q);
        if (la != lb)
            return la < lb ? -1 : 1;
        return (int)*p - (int)*q;
    }
    if (state == 1) {
        if (da && db)
            return (int)*p - (int)*q;
        la = filc_vzero(p);
        lb = filc_vzero(q);
        if (la != lb)
            return la > lb ? -1 : 1;
    }
    return (int)*p - (int)*q;
}

static const unsigned char *filc_dname(const void *ent)
{
    return (const unsigned char *)ent + 19;
}

static int filc_nameord(const unsigned char *p, const unsigned char *q)
{
    while (*p && *p == *q) {
        p++;
        q++;
    }
    return (int)*p - (int)*q;
}

int alphasort(const void *a, const void *b)
{
    const void *const *pa = a;
    const void *const *pb = b;

    if (!a || !b)
        filc_panic("null capability");
    return filc_nameord(filc_dname(*pa), filc_dname(*pb));
}

int versionsort(const void *a, const void *b)
{
    const void *const *pa = a;
    const void *const *pb = b;

    if (!a || !b)
        filc_panic("null capability");
    return filc_vscmp(filc_dname(*pa), filc_dname(*pb));
}

/* The raw jump records this frame's return address. A helper would
 * record its own frame, which is gone before siglongjmp. Words at 64
 * and 72 belong to filc_jmp_save. The mask follows them. */
#define FILC_SIGSETJMP(env, savesigs) \
    do { \
        unsigned long *_p = (env); \
        int _i; \
        for (_i = 0; _i < 25; _i++) { \
            unsigned long _v = _p[_i]; \
            _p[_i] = _v; \
        } \
        if (savesigs) { \
            filc_syscall(14, 0, 0, (long)((char *)(env) + 88), 8, 0, 0); \
            *(int *)((char *)(env) + 80) = 1; \
        } else { \
            *(int *)((char *)(env) + 80) = 0; \
        } \
        filc_jmp_save(env); \
    } while (0)

int sigsetjmp(void *env, int savesigs)
{
    FILC_SIGSETJMP(env, savesigs);
    return filc_raw_setjmp(env);
}

int __sigsetjmp(void *env, int savesigs)
{
    FILC_SIGSETJMP(env, savesigs);
    return filc_raw_setjmp(env);
}

void siglongjmp(void *env, int val)
{
    unsigned long *p = env;
    int i;

    for (i = 0; i < 25; i++) {
        unsigned long v = p[i];

        (void)v;
    }
    if (*(int *)((char *)env + 80))
        filc_syscall(14, 2, (long)((char *)env + 88), 0, 8, 0, 0);
    filc_jmp_restore(env);
    filc_raw_longjmp(env, val);
}

char *optarg;
int optind = 1;
int opterr = 1;
int optopt;

static int filc_optpos;
static int filc_non0 = 1;
static int filc_non1 = 1;

struct filc_option {
    const char *name;
    int has_arg;
    int *flag;
    int val;
};

typedef char filc_option_ok[(sizeof(struct filc_option) == 32) ? 1 : -1];

static void filc_opt_rev(char **argv, int a, int b)
{
    b--;
    while (a < b) {
        char *t = argv[a];

        argv[a] = argv[b];
        argv[b] = t;
        a++;
        b--;
    }
}

/* Put [mid, end) ahead of [start, mid). */
static void filc_opt_rot(char **argv, int start, int mid, int end)
{
    if (start >= mid || mid >= end)
        return;
    filc_opt_rev(argv, start, mid);
    filc_opt_rev(argv, mid, end);
    filc_opt_rev(argv, start, end);
}

static void filc_opt_msg(const char *text, int ch)
{
    char name[128];
    char one[2];
    int n = 0;

    if (!opterr)
        return;
    filc_prog_copy(name, 128);
    while (name[n])
        n++;
    if (n)
        filc_syscall(1, 2, (long)name, n, 0, 0, 0);
    else
        filc_syscall(1, 2, (long)"filc", 4, 0, 0, 0);
    filc_syscall(1, 2, (long)": ", 2, 0, 0, 0);
    n = 0;
    while (text[n])
        n++;
    filc_syscall(1, 2, (long)text, n, 0, 0, 0);
    if (ch) {
        one[0] = (char)ch;
        one[1] = '\n';
        filc_syscall(1, 2, (long)one, 2, 0, 0, 0);
    } else
        filc_syscall(1, 2, (long)"\n", 1, 0, 0, 0);
}

static const char *filc_opt_find(const char *opts, char c)
{
    while (*opts) {
        if (*opts == c)
            return opts;
        opts++;
    }
    return 0;
}

static void filc_opt_lead(const char **ps, int *order, int *miss)
{
    const char *s = *ps;

    *order = 0;
    *miss = '?';
    if (filc_env_lookup("POSIXLY_CORRECT"))
        *order = 1;
    if (*s == '+') {
        *order = 1;
        s++;
    } else if (*s == '-') {
        *order = 2;
        s++;
    }
    if (*s == ':') {
        *miss = ':';
        s++;
    }
    *ps = s;
}

static int filc_opt_done(void)
{
    if (filc_non0 != filc_non1)
        optind = filc_non0;
    filc_non0 = filc_non1 = optind;
    filc_optpos = 0;
    return -1;
}

static int filc_opt_short(char **av, int argc, const char *opts, int miss)
{
    char *s = av[optind];
    char c = s[filc_optpos];
    int at_end;
    const char *p;
    int req = 0;

    filc_optpos++;
    at_end = s[filc_optpos] == 0;
    optopt = (unsigned char)c;
    p = filc_opt_find(opts, c);
    if (!p) {
        optarg = 0;
        if (at_end) {
            filc_optpos = 0;
            optind++;
        }
        if (opterr && miss == '?')
            filc_opt_msg("invalid option -- ", c);
        return '?';
    }
    if (p[1] == ':')
        req = p[2] == ':' ? 2 : 1;
    if (req == 1 && !at_end) {
        optarg = s + filc_optpos;
        filc_optpos = 0;
        optind++;
        return (unsigned char)c;
    }
    if (req == 1) {
        filc_optpos = 0;
        if (optind + 1 >= argc || !av[optind + 1]) {
            optind++;
            optarg = 0;
            if (opterr && miss == '?')
                filc_opt_msg("option requires an argument -- ", c);
            return miss;
        }
        optarg = av[optind + 1];
        optind += 2;
        return (unsigned char)c;
    }
    if (req == 2 && !at_end) {
        optarg = s + filc_optpos;
        filc_optpos = 0;
        optind++;
        return (unsigned char)c;
    }
    optarg = 0;
    if (at_end) {
        filc_optpos = 0;
        optind++;
    }
    return (unsigned char)c;
}

static int filc_long_match(const struct filc_option *lo, const char *name,
    int nlen)
{
    int i;
    int match = -1;

    for (i = 0; lo[i].name; i++) {
        const char *nm = lo[i].name;
        int j = 0;

        while (j < nlen && nm[j] && nm[j] == name[j])
            j++;
        if (j != nlen)
            continue;
        if (nm[j] == 0)
            return i;
        if (match >= 0)
            return -2;
        match = i;
    }
    return match;
}

static int filc_long_span(char **av, int argc, const struct filc_option *lo)
{
    const char *name = av[optind] + 2;
    int nlen = 0;
    int match;

    while (name[nlen] && name[nlen] != '=')
        nlen++;
    if (name[nlen] == '=')
        return 1;
    match = filc_long_match(lo, name, nlen);
    if (match >= 0 && lo[match].has_arg == 1 && optind + 1 < argc &&
            av[optind + 1])
        return 2;
    return 1;
}

static int filc_short_span(char *s, const char *opts, int argc, int ind)
{
    int pos = 1;

    while (s[pos]) {
        char c = s[pos++];
        const char *p = filc_opt_find(opts, c);

        if (p && p[1] == ':' && p[2] != ':') {
            if (s[pos])
                return 1;
            if (ind + 1 < argc)
                return 2;
            return 1;
        }
        if (!p)
            return 1;
    }
    return 1;
}

static int filc_opt_long(char **av, int argc, const struct filc_option *lo,
    int miss, int *longindex)
{
    char *s = av[optind];
    const char *name = s + 2;
    int nlen = 0;
    int match;
    const struct filc_option *o;

    while (name[nlen] && name[nlen] != '=')
        nlen++;
    if (!lo) {
        optopt = 0;
        optarg = 0;
        optind++;
        if (opterr && miss == '?')
            filc_opt_msg("unrecognized option -- ", 0);
        return '?';
    }
    match = filc_long_match(lo, name, nlen);
    if (match < 0) {
        optopt = 0;
        optarg = 0;
        optind++;
        if (opterr && miss == '?')
            filc_opt_msg(match == -2 ? "ambiguous option -- " :
                "unrecognized option -- ", 0);
        return '?';
    }
    o = &lo[match];
    if (longindex)
        *longindex = match;
    if (name[nlen] == '=') {
        if (!o->has_arg) {
            optopt = o->val;
            optarg = 0;
            optind++;
            if (opterr && miss == '?')
                filc_opt_msg("option does not take an argument -- ", 0);
            return '?';
        }
        optarg = (char *)name + nlen + 1;
        optind++;
    } else if (o->has_arg == 1) {
        if (optind + 1 >= argc || !av[optind + 1]) {
            optopt = o->val;
            optarg = 0;
            optind++;
            if (opterr && miss == '?')
                filc_opt_msg("option requires an argument -- ", 0);
            return miss;
        }
        optarg = av[optind + 1];
        optind += 2;
    } else {
        optarg = 0;
        optind++;
    }
    if (o->flag) {
        *o->flag = o->val;
        return 0;
    }
    return o->val;
}

static void filc_opt_place(char **av, int span, int order)
{
    if (order == 0 && filc_non0 != filc_non1) {
        filc_opt_rot(av, filc_non0, optind, optind + span);
        optind = filc_non0;
        filc_non0 += span;
        filc_non1 = filc_non0;
    } else if (order == 0) {
        filc_non0 = optind + span;
        filc_non1 = filc_non0;
    }
}

int getopt_long(int argc, char **argv, const char *optstring,
    const void *longopts, int *longindex)
{
    char **av = argv;
    const struct filc_option *lo = longopts;
    const char *opts;
    int order, miss;

    if (!optstring)
        filc_panic("null capability");
    if (optind <= 0) {
        optind = 1;
        filc_optpos = 0;
    }
    if (filc_optpos == 0 && optind <= 1)
        filc_non0 = filc_non1 = optind;
    opts = optstring;
    filc_opt_lead(&opts, &order, &miss);
    if (filc_optpos > 0)
        return filc_opt_short(av, argc, opts, miss);
    for (;;) {
        char *s;
        int span;

        if (optind >= argc || !av || !av[optind])
            return filc_opt_done();
        s = av[optind];
        if (s[0] != '-' || s[1] == 0) {
            if (order == 1)
                return filc_opt_done();
            if (order == 2) {
                optarg = s;
                optind++;
                return 1;
            }
            if (filc_non0 == filc_non1)
                filc_non0 = optind;
            optind++;
            filc_non1 = optind;
            continue;
        }
        if (s[1] == '-' && s[2] == 0) {
            filc_opt_place(av, 1, order);
            optind++;
            return filc_opt_done();
        }
        if (s[1] == '-')
            span = lo ? filc_long_span(av, argc, lo) : 1;
        else
            span = filc_short_span(s, opts, argc, optind);
        filc_opt_place(av, span, order);
        s = av[optind];
        if (s[1] == '-')
            return filc_opt_long(av, argc, lo, miss, longindex);
        filc_optpos = 1;
        return filc_opt_short(av, argc, opts, miss);
    }
}

int getopt(int argc, char **argv, const char *optstring)
{
    return getopt_long(argc, argv, optstring, 0, 0);
}

/* AF_INET is 2 and AF_INET6 is 10. A bad family is EAFNOSUPPORT.
 * inet_pton leaves a bad text unparsed and does not write. inet_ntop
 * writes the text only when the buffer can hold it, including the NUL. */

static int filc_hexv(int c)
{
    if (c >= '0' && c <= '9')
        return c - '0';
    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;
    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;
    return -1;
}

static int filc_ip4(const char *s, unsigned char *d)
{
    int i;

    for (i = 0; i < 4; i++) {
        int v = 0;
        int digits = 0;

        if (*s < '0' || *s > '9')
            return 0;
        if (s[0] == '0' && s[1] >= '0' && s[1] <= '9')
            return 0;
        while (*s >= '0' && *s <= '9') {
            v = v * 10 + (*s - '0');
            digits++;
            if (digits > 3 || v > 255)
                return 0;
            s++;
        }
        if (!digits)
            return 0;
        d[i] = (unsigned char)v;
        if (i < 3) {
            if (*s != '.')
                return 0;
            s++;
        }
    }
    return *s == 0;
}

static int filc_ip6(const char *s, unsigned char *d)
{
    unsigned char buf[16];
    unsigned char out[16];
    int n = 0;
    int compress = -1;
    int i;

    if (!s[0])
        return 0;
    if (s[0] == ':') {
        if (s[1] != ':')
            return 0;
        compress = 0;
        s += 2;
    }
    while (*s) {
        int dot = 0;
        const char *t = s;

        while (*t && *t != ':') {
            if (*t == '.')
                dot = 1;
            t++;
        }
        if (dot) {
            if (n > 12 || !filc_ip4(s, buf + n))
                return 0;
            n += 4;
            break;
        } else {
            int v = 0;
            int digits = 0;
            int h;

            h = filc_hexv(*s);
            if (h < 0)
                return 0;
            while (digits < 4 && (h = filc_hexv(*s)) >= 0) {
                v = (v << 4) | h;
                digits++;
                s++;
            }
            if (filc_hexv(*s) >= 0 || digits == 0)
                return 0;
            if (n > 14)
                return 0;
            buf[n++] = (unsigned char)(v >> 8);
            buf[n++] = (unsigned char)v;
            if (!*s)
                break;
            if (*s != ':')
                return 0;
            s++;
            if (*s == ':') {
                if (compress >= 0)
                    return 0;
                compress = n;
                s++;
                if (!*s)
                    break;
            } else if (!*s)
                return 0;
        }
    }
    if (compress < 0) {
        if (n != 16)
            return 0;
        for (i = 0; i < 16; i++)
            d[i] = buf[i];
        return 1;
    }
    if (16 - n < 2)
        return 0;
    {
        int z = 16 - n;
        int tail = n - compress;

        for (i = 0; i < compress; i++)
            out[i] = buf[i];
        for (i = 0; i < z; i++)
            out[compress + i] = 0;
        for (i = 0; i < tail; i++)
            out[compress + z + i] = buf[compress + i];
    }
    for (i = 0; i < 16; i++)
        d[i] = out[i];
    return 1;
}

static int filc_putu(char *d, unsigned v)
{
    char rev[4];
    int n = 0;
    int i = 0;

    if (!v) {
        d[0] = '0';
        return 1;
    }
    while (v) {
        rev[n++] = (char)('0' + v % 10);
        v /= 10;
    }
    while (n > 0)
        d[i++] = rev[--n];
    return i;
}

static int filc_putx(char *d, unsigned v)
{
    char rev[4];
    int n = 0;
    int i = 0;

    if (!v) {
        d[0] = '0';
        return 1;
    }
    while (v) {
        int h = (int)(v & 0xf);

        rev[n++] = (char)(h < 10 ? '0' + h : 'a' + h - 10);
        v >>= 4;
    }
    while (n > 0)
        d[i++] = rev[--n];
    return i;
}

int inet_pton(int af, const char *src, void *dst)
{
    unsigned char tmp[16];
    int i;
    int n;

    if (af == 2)
        n = 4;
    else if (af == 10)
        n = 16;
    else {
        filc_seterr(97);
        return -1;
    }
    if (n == 4) {
        if (!filc_ip4(src, tmp))
            return 0;
    } else if (!filc_ip6(src, tmp))
        return 0;
    for (i = 0; i < n; i++)
        ((unsigned char *)dst)[i] = tmp[i];
    return 1;
}

const char *inet_ntop(int af, const void *src, char *dst, unsigned size)
{
    const unsigned char *b;
    char tmp[48];
    int n = 0;
    int i;

    if (af != 2 && af != 10) {
        filc_seterr(97);
        filc_set_ret(0);
        return 0;
    }
    b = src;
    if (af == 2) {
        for (i = 0; i < 4; i++) {
            if (i)
                tmp[n++] = '.';
            n += filc_putu(tmp + n, b[i]);
        }
    } else {
        int mapped = 1;
        unsigned g[8];
        int best = -1;
        int bestn = 0;
        int run = -1;
        int runn = 0;

        for (i = 0; i < 10; i++)
            if (b[i])
                mapped = 0;
        if (b[10] != 0xff || b[11] != 0xff)
            mapped = 0;
        if (!mapped && !b[0] && !b[1] && !b[2] && !b[3] && !b[4]
                && !b[5] && !b[6] && !b[7] && !b[8] && !b[9]
                && !b[10] && !b[11] && (b[12] || b[13]))
            mapped = 2;
        if (mapped) {
            const char *p = mapped == 1 ? "::ffff:" : "::";

            while (*p)
                tmp[n++] = *p++;
            for (i = 0; i < 4; i++) {
                if (i)
                    tmp[n++] = '.';
                n += filc_putu(tmp + n, b[12 + i]);
            }
        } else {
            for (i = 0; i < 8; i++)
                g[i] = ((unsigned)b[i * 2] << 8) | b[i * 2 + 1];
            for (i = 0; i < 8; i++) {
                if (!g[i]) {
                    if (run < 0) {
                        run = i;
                        runn = 1;
                    } else
                        runn++;
                } else if (run >= 0) {
                    if (runn > bestn) {
                        best = run;
                        bestn = runn;
                    }
                    run = -1;
                    runn = 0;
                }
            }
            if (runn > bestn) {
                best = run;
                bestn = runn;
            }
            if (bestn < 2)
                best = -1;
            for (i = 0; i < 8;) {
                if (best >= 0 && i == best) {
                    tmp[n++] = ':';
                    tmp[n++] = ':';
                    i += bestn;
                    continue;
                }
                if (n > 0 && tmp[n - 1] != ':')
                    tmp[n++] = ':';
                n += filc_putx(tmp + n, g[i]);
                i++;
            }
        }
    }
    tmp[n] = 0;
    if (size < (unsigned)n + 1) {
        filc_seterr(28);
        filc_set_ret(0);
        return 0;
    }
    for (i = 0; i <= n; i++)
        dst[i] = tmp[i];
    return dst;
}

/* One to four dotted parts. A leading 0 is octal and 0x is hex.
 * The last part holds the bytes still open. Whitespace ends the
 * text, and a bad text does not write. */

static int filc_ipws(int c)
{
    return c == ' ' || (c >= 9 && c <= 13);
}

static int filc_ipdig(unsigned long *v, int base, int digit)
{
    if (*v > 0xfffffffful / (unsigned)base)
        return 0;
    if (*v == 0xfffffffful / (unsigned)base
            && (unsigned)digit > 0xfffffffful % (unsigned)base)
        return 0;
    *v = *v * (unsigned)base + (unsigned)digit;
    return 1;
}

static int filc_ipnum(const char **ps, unsigned *out)
{
    const char *s = *ps;
    unsigned long v = 0;
    int base = 10;
    int digits = 0;

    if (s[0] == '0' && (s[1] == 'x' || s[1] == 'X')) {
        base = 16;
        s += 2;
    } else if (s[0] == '0')
        base = 8;
    if (base == 16) {
        int h;

        while ((h = filc_hexv(*s)) >= 0) {
            if (!filc_ipdig(&v, 16, h))
                return 0;
            digits++;
            s++;
        }
    } else if (base == 8) {
        while (*s >= '0' && *s <= '7') {
            if (!filc_ipdig(&v, 8, *s - '0'))
                return 0;
            digits++;
            s++;
        }
        if (*s >= '8' && *s <= '9')
            return 0;
    } else {
        if (*s < '0' || *s > '9')
            return 0;
        while (*s >= '0' && *s <= '9') {
            if (!filc_ipdig(&v, 10, *s - '0'))
                return 0;
            digits++;
            s++;
        }
    }
    if (!digits)
        return 0;
    *out = (unsigned)v;
    *ps = s;
    return 1;
}

static int filc_aton(const char *s, unsigned char *d)
{
    unsigned p[4];
    int n = 0;
    int i;

    for (;;) {
        if (n == 4 || !filc_ipnum(&s, &p[n]))
            return 0;
        n++;
        if (*s != '.')
            break;
        s++;
    }
    if (*s && !filc_ipws(*s))
        return 0;
    if (n == 1) {
        d[0] = (unsigned char)(p[0] >> 24);
        d[1] = (unsigned char)(p[0] >> 16);
        d[2] = (unsigned char)(p[0] >> 8);
        d[3] = (unsigned char)p[0];
    } else if (n == 2) {
        if (p[0] > 0xff || p[1] > 0xffffffu)
            return 0;
        d[0] = (unsigned char)p[0];
        d[1] = (unsigned char)(p[1] >> 16);
        d[2] = (unsigned char)(p[1] >> 8);
        d[3] = (unsigned char)p[1];
    } else if (n == 3) {
        if (p[0] > 0xff || p[1] > 0xff || p[2] > 0xffffu)
            return 0;
        d[0] = (unsigned char)p[0];
        d[1] = (unsigned char)p[1];
        d[2] = (unsigned char)(p[2] >> 8);
        d[3] = (unsigned char)p[2];
    } else {
        for (i = 0; i < 4; i++)
            if (p[i] > 0xff)
                return 0;
        for (i = 0; i < 4; i++)
            d[i] = (unsigned char)p[i];
    }
    return 1;
}

int inet_aton(const char *cp, void *dst)
{
    unsigned char tmp[4];
    int i;

    if (!filc_aton(cp, tmp))
        return 0;
    if (!dst)
        return 1;
    for (i = 0; i < 4; i++)
        ((unsigned char *)dst)[i] = tmp[i];
    return 1;
}

unsigned inet_addr(const char *cp)
{
    unsigned char tmp[4];

    if (!filc_aton(cp, tmp))
        return 0xffffffffu;
    return (unsigned)tmp[0] | ((unsigned)tmp[1] << 8)
        | ((unsigned)tmp[2] << 16) | ((unsigned)tmp[3] << 24);
}

struct filc_in_addr {
    unsigned s_addr;
};

typedef char filc_in_addr_ok[(sizeof(struct filc_in_addr) == 4) ? 1 : -1];

static char filc_ntoa_buf[16];

/* The static text is sixteen bytes. A later call replaces it. */
char *inet_ntoa(struct filc_in_addr in)
{
    unsigned char b[4];
    unsigned a = in.s_addr;
    int n = 0;
    int i;

    b[0] = (unsigned char)a;
    b[1] = (unsigned char)(a >> 8);
    b[2] = (unsigned char)(a >> 16);
    b[3] = (unsigned char)(a >> 24);
    for (i = 0; i < 4; i++) {
        if (i)
            filc_ntoa_buf[n++] = '.';
        n += filc_putu(filc_ntoa_buf + n, b[i]);
    }
    filc_ntoa_buf[n] = 0;
    return filc_ntoa_buf;
}

/* Linux request bits: size is 14 bits at shift 16, direction at shift 30.
 * A zero size leaves the third argument as an integer. */
int ioctl(int fd, unsigned long req, long arg)
{
    unsigned size = (unsigned)((req >> 16) & 0x3fffu);
    unsigned dir = (unsigned)((req >> 30) & 3u);
    long r;

    if (size) {
        if (dir == 1u) {
            if (filc_acc((const unsigned char *)arg, size) == 256)
                return 0;
        } else
            filc_rw((void *)arg, size);
    }
    r = filc_syscall(16, fd, (long)req, arg, 0, 0, 0);
    return (int)filc_iov_end(r);
}

static char filc_pw_name[64];
static char filc_pw_passwd[64];
static char filc_pw_gecos[128];
static char filc_pw_dir[128];
static char filc_pw_shell[64];
static struct {
    char *pw_name;
    char *pw_passwd;
    unsigned pw_uid;
    unsigned pw_gid;
    char *pw_gecos;
    char *pw_dir;
    char *pw_shell;
} filc_pw;

static int filc_pw_copy(char *dst, unsigned long max, const char *src,
    unsigned long n)
{
    unsigned long i;

    if (n + 1 > max)
        return -1;
    for (i = 0; i < n; i++)
        dst[i] = src[i];
    dst[n] = 0;
    return 0;
}

static int filc_pw_num(const char *s, unsigned long n, unsigned *out)
{
    unsigned long i, v;

    if (!n)
        return -1;
    v = 0;
    for (i = 0; i < n; i++) {
        if (s[i] < '0' || s[i] > '9')
            return -1;
        v = v * 10 + (unsigned)(s[i] - '0');
        if (v > 0xfffffffful)
            return -1;
    }
    *out = (unsigned)v;
    return 0;
}

static int filc_pw_fill(const char *line, unsigned want)
{
    const char *f[7];
    unsigned long n[7];
    unsigned long i, k, start;
    unsigned uid, gid;

    i = 0;
    for (k = 0; k < 7; k++) {
        start = i;
        while (line[i] && line[i] != ':' && !(k == 6 && line[i] == '\n'))
            i++;
        f[k] = line + start;
        n[k] = i - start;
        if (k < 6) {
            if (line[i] != ':')
                return 0;
            i++;
        }
    }
    if (filc_pw_num(f[2], n[2], &uid) < 0 || uid != want)
        return 0;
    if (filc_pw_num(f[3], n[3], &gid) < 0)
        return 0;
    if (filc_pw_copy(filc_pw_name, sizeof filc_pw_name, f[0], n[0]) < 0)
        return -1;
    if (filc_pw_copy(filc_pw_passwd, sizeof filc_pw_passwd, f[1], n[1]) < 0)
        return -1;
    if (filc_pw_copy(filc_pw_gecos, sizeof filc_pw_gecos, f[4], n[4]) < 0)
        return -1;
    if (filc_pw_copy(filc_pw_dir, sizeof filc_pw_dir, f[5], n[5]) < 0)
        return -1;
    if (filc_pw_copy(filc_pw_shell, sizeof filc_pw_shell, f[6], n[6]) < 0)
        return -1;
    filc_pw.pw_name = filc_pw_name;
    filc_pw.pw_passwd = filc_pw_passwd;
    filc_pw.pw_uid = uid;
    filc_pw.pw_gid = gid;
    filc_pw.pw_gecos = filc_pw_gecos;
    filc_pw.pw_dir = filc_pw_dir;
    filc_pw.pw_shell = filc_pw_shell;
    return 1;
}

void *getpwuid(unsigned uid)
{
    char chunk[256];
    char line[512];
    unsigned long linelen;
    int skip, got;
    long fd, r, i;

    fd = filc_syscall(2, (long)"/etc/passwd", 0, 0, 0, 0, 0);
    if (fd < 0) {
        filc_set_ret(0);
        return 0;
    }
    linelen = 0;
    skip = 0;
    for (;;) {
        r = filc_syscall(0, fd, (long)chunk, 256, 0, 0, 0);
        if (r < 0) {
            filc_syscall(3, fd, 0, 0, 0, 0, 0);
            filc_set_ret(0);
            return 0;
        }
        if (r == 0)
            break;
        for (i = 0; i < r; i++) {
            if (chunk[i] == '\n') {
                if (!skip) {
                    line[linelen] = 0;
                    got = filc_pw_fill(line, uid);
                    if (got) {
                        filc_syscall(3, fd, 0, 0, 0, 0, 0);
                        if (got < 0) {
                            filc_seterr(34);
                            filc_set_ret(0);
                            return 0;
                        }
                        return &filc_pw;
                    }
                }
                linelen = 0;
                skip = 0;
            } else if (!skip) {
                if (linelen + 1 >= sizeof line)
                    skip = 1;
                else
                    line[linelen++] = chunk[i];
            }
        }
    }
    if (!skip && linelen) {
        line[linelen] = 0;
        got = filc_pw_fill(line, uid);
        if (got > 0) {
            filc_syscall(3, fd, 0, 0, 0, 0, 0);
            return &filc_pw;
        }
    }
    filc_syscall(3, fd, 0, 0, 0, 0, 0);
    filc_set_ret(0);
    return 0;
}

static void filc_assert_walk(const char *s)
{
    if (!s)
        filc_panic("null capability");
    while (*s)
        s++;
}

static unsigned filc_assert_put(char *dst, unsigned line)
{
    char tmp[16];
    unsigned n = 0, i;

    if (line == 0) {
        dst[0] = '0';
        return 1;
    }
    while (line) {
        tmp[n++] = (char)('0' + (line % 10));
        line /= 10;
    }
    for (i = 0; i < n; i++)
        dst[i] = tmp[n - 1 - i];
    return n;
}

static void filc_assert_write(const char *s)
{
    unsigned n = 0;

    while (s[n])
        n++;
    if (n)
        filc_syscall(1, 2, (long)s, n, 0, 0, 0);
}

void __assert_fail(const char *assertion, const char *file, unsigned line,
    const char *function)
{
    char num[16];
    unsigned n;

    filc_assert_walk(assertion);
    filc_assert_walk(file);
    if (function)
        filc_assert_walk(function);
    filc_assert_write(file);
    filc_syscall(1, 2, (long)":", 1, 0, 0, 0);
    n = filc_assert_put(num, line);
    filc_syscall(1, 2, (long)num, n, 0, 0, 0);
    filc_syscall(1, 2, (long)": ", 2, 0, 0, 0);
    if (function) {
        filc_assert_write(function);
        filc_syscall(1, 2, (long)": ", 2, 0, 0, 0);
    }
    filc_assert_write("Assertion `");
    filc_assert_write(assertion);
    filc_assert_write("' failed.\n");
    filc_syscall(231, 134, 0, 0, 0, 0, 0);
    for (;;)
        ;
}
