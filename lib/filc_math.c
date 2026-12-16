/* filc_math.c - freestanding math, complex, and fenv.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later. One member, so the rounding state and the
 * hardware helpers stay with the functions that use them.
 *
 * Compiled with -filc and without -nostdlib. A public libc name
 * here would be intercepted. Helpers stay static. No unsigned
 * integer is converted to a floating value.
 */
extern int *__errno_location(void);

typedef struct { double hi, lo; } dd;
typedef struct { float re, im; } float_complex;
typedef struct { double re, im; } double_complex;
typedef struct { long double re, im; } long_double_complex;

static void edom(void) { *__errno_location() = 33; }
static void erange(void) { *__errno_location() = 34; }

static unsigned long long dbits(double x)
{
    union { double d; unsigned long long u; } v;
    v.d = x;
    return v.u;
}

static double dfrom(unsigned long long u)
{
    union { double d; unsigned long long u; } v;
    v.u = u;
    return v.d;
}

static unsigned fbits(float x)
{
    union { float f; unsigned u; } v;
    v.f = x;
    return v.u;
}

static float ffrom(unsigned u)
{
    union { float f; unsigned u; } v;
    v.u = u;
    return v.f;
}

static double qnan(void) { return dfrom(0x7ff8000000000000ULL); }
static double nnan(void) { return dfrom(0xfff8000000000000ULL); }
static double pinf(void) { return dfrom(0x7ff0000000000000ULL); }
static double ninf(void) { return dfrom(0xfff0000000000000ULL); }

static int filc_isnan(double x) { return x != x; }
static int filc_isinf(double x)
{
    return (dbits(x) & 0x7fffffffffffffffULL) == 0x7ff0000000000000ULL;
}

static double filc_fabs(double x)
{
    return dfrom(dbits(x) & 0x7fffffffffffffffULL);
}

static double filc_copysign(double x, double y)
{
    return dfrom((dbits(x) & 0x7fffffffffffffffULL)
        | (dbits(y) & 0x8000000000000000ULL));
}

static double filc_trunc(double x)
{
    unsigned long long u = dbits(x);
    int exp = (int)((u >> 52) & 0x7ff) - 1023;

    if (((u >> 52) & 0x7ff) == 0x7ff)
        return x;
    if (exp >= 52)
        return x;
    if (exp < 0)
        return dfrom(u & 0x8000000000000000ULL);
    u &= ~((1ULL << (52 - exp)) - 1);
    return dfrom(u);
}

static int filc_neg(double x)
{
    return (dbits(x) >> 63) != 0;
}

static double filc_floor(double x)
{
    double t = filc_trunc(x);

    if (t == x || filc_isnan(x))
        return x;
    if (filc_neg(x))
        return t - 1.0;
    return t;
}

static double filc_ceil(double x)
{
    double t = filc_trunc(x);

    if (t == x || filc_isnan(x))
        return x;
    if (!filc_neg(x))
        return t + 1.0;
    return t;
}

static double filc_rint(double x)
{
    double t = filc_trunc(x);
    double ad = filc_fabs(x - t);
    unsigned long long twice;

    /* 2*|fraction| compared as bits, so a constant 0.5 is not a
     * floating compare. */
    twice = dbits(ad + ad);
    if (twice < 0x3ff0000000000000ULL)
        return t;
    if (twice > 0x3ff0000000000000ULL || ((long long)t & 1) != 0) {
        if (!filc_neg(x))
            return t + 1.0;
        return t - 1.0;
    }
    return t;
}

static double filc_round(double x)
{
    double t = filc_trunc(x);
    double f = x - t;

    if (filc_isnan(x) || filc_isinf(x))
        return x;
    if (!filc_neg(x)) {
        if (f >= 0.5)
            return t + 1.0;
        return t;
    }
    if (f <= -0.5)
        return t - 1.0;
    return t;
}

static double filc_frexp(double x, int *e)
{
    unsigned long long u = dbits(x);
    int ex = (int)((u >> 52) & 0x7ff);

    if (x == 0 || ex == 0x7ff) {
        *e = 0;
        return x;
    }
    if (ex == 0) {
        double s = filc_frexp(x * 0x1p54, e);
        *e -= 54;
        return s;
    }
    *e = ex - 1022;
    u = (u & 0x800fffffffffffffULL) | (1022ULL << 52);
    return dfrom(u);
}

static double filc_scalbn(double x, int n)
{
    unsigned long long u = dbits(x);
    int ex = (int)((u >> 52) & 0x7ff);
    unsigned long long sig;
    int sh;

    if (x == 0 || ex == 0x7ff)
        return x;
    if (ex == 0)
        return filc_scalbn(x * 0x1p54, n - 54);
    ex += n;
    if (ex >= 0x7ff)
        return filc_copysign(pinf(), x);
    if (ex <= 0) {
        if (ex < -52)
            return filc_copysign(0.0, x);
        sig = (u & 0x000fffffffffffffULL) | 0x0010000000000000ULL;
        sh = 1 - ex;
        sig >>= sh;
        return dfrom((u & 0x8000000000000000ULL) | sig);
    }
    return dfrom((u & 0x800fffffffffffffULL) | ((unsigned long long)ex << 52));
}

asm(
    ".text\n"
    ".globl filc_hw_sqrtsd\n"
    "filc_hw_sqrtsd:\n"
    "sqrtsd %xmm0, %xmm0\n"
    "ret\n"
    ".globl filc_hw_sqrtss\n"
    "filc_hw_sqrtss:\n"
    "sqrtss %xmm0, %xmm0\n"
    "ret\n"
    ".globl filc_hw_fsqrtp\n"
    "filc_hw_fsqrtp:\n"
    "fldt (%rsi)\n"
    "fsqrt\n"
    "fstpt (%rdi)\n"
    "ret\n"
    ".globl filc_hw_stmxcsr\n"
    "filc_hw_stmxcsr:\n"
    "stmxcsr (%rdi)\n"
    "ret\n"
    ".globl filc_hw_ldmxcsr\n"
    "filc_hw_ldmxcsr:\n"
    "ldmxcsr (%rdi)\n"
    "ret\n"
    ".globl filc_hw_fnstcw\n"
    "filc_hw_fnstcw:\n"
    "fnstcw (%rdi)\n"
    "ret\n"
    ".globl filc_hw_fldcw\n"
    "filc_hw_fldcw:\n"
    "fldcw (%rdi)\n"
    "ret\n"
    ".globl filc_hw_fnstsw\n"
    "filc_hw_fnstsw:\n"
    "fnstsw %ax\n"
    "movzwl %ax, %eax\n"
    "ret\n"
    ".globl filc_hw_fnstenv\n"
    "filc_hw_fnstenv:\n"
    "fnstenv (%rdi)\n"
    "ret\n"
    ".globl filc_hw_fldenv\n"
    "filc_hw_fldenv:\n"
    "fldenv (%rdi)\n"
    "ret\n"
);

extern double filc_hw_sqrtsd(double);
extern float filc_hw_sqrtss(float);
extern void filc_hw_fsqrtp(long double *, const long double *);
extern void filc_hw_stmxcsr(unsigned *);
extern void filc_hw_ldmxcsr(const unsigned *);
extern void filc_hw_fnstcw(unsigned short *);
extern void filc_hw_fldcw(const unsigned short *);
extern unsigned filc_hw_fnstsw(void);
extern void filc_hw_fnstenv(void *);
extern void filc_hw_fldenv(const void *);

static double filc_sqrt(double x)
{
    if (x < 0) {
        edom();
        return nnan();
    }
    return filc_hw_sqrtsd(x);
}

static dd dd_set(double h, double l)
{
    dd r;
    r.hi = h;
    r.lo = l;
    return r;
}

static dd two(double a, double b)
{
    double s = a + b;
    double v = s - a;
    double e = (a - (s - v)) + (b - v);
    return dd_set(s, e);
}

static dd dsum(dd a, dd b)
{
    dd s = two(a.hi, b.hi);
    return two(s.hi, s.lo + a.lo + b.lo);
}

static dd dneg(dd a) { return dd_set(-a.hi, -a.lo); }
static dd dsub(dd a, dd b) { return dsum(a, dneg(b)); }

static dd smul(double a, double b)
{
    const double c = 134217729.0;
    double ah, al, bh, bl, p, e;

    ah = c * a;
    ah = ah - (ah - a);
    al = a - ah;
    bh = c * b;
    bh = bh - (bh - b);
    bl = b - bh;
    p = a * b;
    e = ((ah * bh - p) + ah * bl + al * bh) + al * bl;
    return dd_set(p, e);
}

static dd dmul(dd a, dd b)
{
    dd p = smul(a.hi, b.hi);
    return two(p.hi, p.lo + (a.hi * b.lo + a.lo * b.hi));
}

static dd dmuld(dd a, double b)
{
    dd p = smul(a.hi, b);
    return two(p.hi, p.lo + a.lo * b);
}

static dd ddiv(dd a, dd b)
{
    double q1 = a.hi / b.hi;
    dd r = dsub(a, dmuld(b, q1));
    double q2 = (r.hi + r.lo) / b.hi;
    return two(q1, q2);
}

static double dd_d(dd a) { return a.hi + a.lo; }

static dd dd_sc(dd a, int n)
{
    return dd_set(filc_scalbn(a.hi, n), filc_scalbn(a.lo, n));
}

static const dd LN2 = { 0x1.62e42fefa39efp-1, 0x1.abc9e3b39803fp-56 };
static const dd INV = { 0x1.71547652b82fep+0, 0x1.777d0ffda0d24p-56 };
static const dd PI = { 0x1.921fb54442d18p+1, 0x1.1a62633145c07p-53 };
static const dd LN10 = { 0x1.26bb1bbb55516p+1, -0x1.f48ad494ea3e9p-53 };

static double filc_exp(double x)
{
    dd xd, g, term, sum;
    double nd;
    int n, k;

    if (filc_isnan(x))
        return x;
    /* Integer compare. A double compare of a constant in this
     * function was emitted as a compare of x with itself. */
    if (!filc_neg(x) && dbits(x) > 0x40862e42fefa39efULL) {
        erange();
        return pinf();
    }
    if (filc_neg(x) && dbits(x) > 0xc0874910d52d3052ULL) {
        erange();
        return 0.0;
    }
    xd = dd_set(x, 0);
    nd = filc_rint(dd_d(dmul(xd, INV)));
    n = (int)nd;
    g = dsub(xd, dmuld(LN2, nd));
    term = dd_set(1, 0);
    sum = term;
    for (k = 1; k <= 40; k++) {
        term = dmuld(dmul(term, g), 1.0 / (double)k);
        sum = dsum(sum, term);
    }
    return dd_d(dd_sc(sum, n));
}

static dd logdd(double x)
{
    int e, k;
    double m;
    dd s, s2, term, sum;

    m = filc_frexp(x, &e);
    if (dbits(m) < 0x3fe6a09e667f3bcdULL) {
        m *= 2;
        e--;
    }
    s = ddiv(dd_set(m - 1.0, 0), dd_set(m + 1.0, 0));
    s2 = dmul(s, s);
    term = s;
    sum = s;
    for (k = 1; k < 50; k++) {
        term = dmul(term, s2);
        sum = dsum(sum, dmuld(term, 1.0 / (double)(2 * k + 1)));
    }
    return dsum(dmuld(LN2, (double)e), dmuld(sum, 2.0));
}

static double filc_log(double x)
{
    if (filc_isnan(x))
        return x;
    if (x < 0) {
        edom();
        return nnan();
    }
    if (x == 0) {
        erange();
        return ninf();
    }
    if (filc_isinf(x))
        return x;
    return dd_d(logdd(x));
}

static int filc_isint(double y)
{
    if (filc_isnan(y) || filc_isinf(y))
        return 0;
    if (filc_fabs(y) >= 9007199254740992.0)
        return 1;
    return y == filc_trunc(y);
}

static double filc_powi(double x, long n)
{
    double r = 1;
    unsigned long u;
    int inv = 0;

    if (n < 0) {
        inv = 1;
        u = (unsigned long)(-n);
    } else {
        u = (unsigned long)n;
    }
    while (u) {
        if (u & 1)
            r *= x;
        x *= x;
        u >>= 1;
    }
    if (inv)
        r = 1 / r;
    return r;
}

static double filc_pow(double x, double y)
{
    int negx;

    if (y == 0)
        return 1;
    if (filc_isnan(x) || filc_isnan(y))
        return qnan();
    negx = filc_neg(x) && (dbits(x) << 1) != 0;
    if (negx && !filc_isint(y)) {
        edom();
        return nnan();
    }
    if (filc_isint(y) && dbits(filc_fabs(y)) < 0x41e0000000000000ULL)
        return filc_powi(x, (long)y);
    if ((dbits(x) << 1) == 0)
        return filc_neg(y) ? pinf() : 0.0;
    if (negx) {
        edom();
        return nnan();
    }
    return filc_exp(y * filc_log(x));
}

static double filc_cbrt(double x)
{
    int neg = x < 0;
    double y, y2;
    int i;

    if (neg)
        x = -x;
    if (x == 0 || filc_isnan(x) || filc_isinf(x))
        return neg ? -x : x;
    y = filc_exp(dd_d(dmuld(logdd(x), 1.0 / 3.0)));
    for (i = 0; i < 2; i++) {
        y2 = y * y;
        y = (2 * y + x / y2) / 3;
    }
    return neg ? -y : y;
}

static double filc_atan(double x)
{
    dd z, z2, term, sum;
    int neg, inv, k;
    double a;

    if (x == 0 || filc_isnan(x))
        return x;
    if (filc_isinf(x))
        return filc_copysign(PI.hi / 2, x);
    neg = x < 0;
    a = filc_fabs(x);
    inv = a > 1;
    if (inv)
        a = 1 / a;
    z = dd_set(a, 0);
    z2 = dmul(z, z);
    term = z;
    sum = z;
    for (k = 1; k < 40; k++) {
        term = dmul(term, z2);
        if (k & 1)
            sum = dsub(sum, dmuld(term, 1.0 / (double)(2 * k + 1)));
        else
            sum = dsum(sum, dmuld(term, 1.0 / (double)(2 * k + 1)));
    }
    a = dd_d(sum);
    if (inv)
        a = PI.hi / 2 - a;
    return neg ? -a : a;
}

static double filc_atan2(double y, double x)
{
    if (filc_isnan(y) || filc_isnan(x))
        return qnan();
    if (y == 0) {
        if (x < 0 || (x == 0 && filc_isinf(x)))
            return filc_copysign(PI.hi, y);
        return filc_copysign(0.0, y);
    }
    if (x == 0)
        return filc_copysign(PI.hi / 2, y);
    if (filc_isinf(y) && filc_isinf(x)) {
        if ((dbits(x) >> 63) != 0)
            return filc_copysign(3 * PI.hi / 4, y);
        return filc_copysign(PI.hi / 4, y);
    }
    if (x > 0)
        return filc_atan(y / x);
    if (y >= 0)
        return filc_atan(y / x) + PI.hi;
    return filc_atan(y / x) - PI.hi;
}

static double filc_hypot(double x, double y)
{
    double r;

    x = filc_fabs(x);
    y = filc_fabs(y);
    if (x < y) {
        r = x;
        x = y;
        y = r;
    }
    if (x == 0 || filc_isnan(y))
        return x + y;
    if (filc_isinf(x))
        return x;
    r = y / x;
    return x * filc_sqrt(1 + r * r);
}

static double filc_sin(double x)
{
    dd z, z2, term, sum;
    int neg, k;

    if (x == 0 || filc_isnan(x))
        return x;
    neg = x < 0;
    if (neg)
        x = -x;
    if (x > 0x1.921fb54442d18p+0) {
        double q = filc_rint(x / PI.hi);
        x = x - q * PI.hi;
        if (((long)q) & 1)
            neg = !neg;
        if (x < 0) {
            x = -x;
            neg = !neg;
        }
    }
    z = dd_set(x, 0);
    z2 = dmul(z, z);
    term = z;
    sum = z;
    for (k = 1; k < 20; k++) {
        term = dmul(term, z2);
        term = dmuld(term, 1.0 / (double)(2 * k * (2 * k + 1)));
        if (k & 1)
            sum = dsub(sum, term);
        else
            sum = dsum(sum, term);
    }
    x = dd_d(sum);
    return neg ? -x : x;
}

static double filc_cos(double x)
{
    if (x == 0)
        return 1;
    return filc_sin(x + PI.hi / 2);
}

double sqrt(double x) { return filc_sqrt(x); }

float sqrtf(float x)
{
    if (x < 0) {
        edom();
        return ffrom(0xffc00000u);
    }
    return filc_hw_sqrtss(x);
}

long double sqrtl(long double x)
{
    long double r;

    if (x < 0) {
        edom();
        r = (long double)nnan();
        return r;
    }
    filc_hw_fsqrtp(&r, &x);
    return r;
}

double fabs(double x) { return filc_fabs(x); }

float fabsf(float x)
{
    return ffrom(fbits(x) & 0x7fffffffu);
}

double ceil(double x) { return filc_ceil(x); }
double floor(double x) { return filc_floor(x); }
double trunc(double x) { return filc_trunc(x); }
double round(double x) { return filc_round(x); }
double rint(double x) { return filc_rint(x); }
double nearbyint(double x) { return filc_rint(x); }

long lrint(double x) { return (long)filc_rint(x); }
long long llrint(double x) { return (long long)filc_rint(x); }
long lround(double x) { return (long)filc_round(x); }

double exp(double x) { return filc_exp(x); }
double expm1(double x)
{
    if (x == 0 || filc_isnan(x))
        return x;
    return filc_exp(x) - 1;
}

double log(double x) { return filc_log(x); }

double log10(double x)
{
    if (filc_isnan(x))
        return x;
    if (x < 0) {
        edom();
        return nnan();
    }
    if (x == 0) {
        erange();
        return ninf();
    }
    return dd_d(ddiv(logdd(x), LN10));
}

double log2(double x)
{
    int e = 0;
    double m;

    if (filc_isnan(x))
        return x;
    if (x < 0) {
        edom();
        return nnan();
    }
    if (x == 0) {
        erange();
        return ninf();
    }
    m = filc_frexp(x, &e);
    if (m == 0.5)
        return (double)(e - 1);
    return dd_d(ddiv(logdd(x), LN2));
}

double log1p(double x)
{
    if (x == 0 || filc_isnan(x))
        return x;
    if (x < -1) {
        edom();
        return nnan();
    }
    if (x == -1) {
        erange();
        return ninf();
    }
    return filc_log(1 + x);
}

double pow(double x, double y) { return filc_pow(x, y); }

double cbrt(double x) { return filc_cbrt(x); }

double sin(double x) { return filc_sin(x); }
float sinf(float x) { return (float)filc_sin((double)x); }
long double sinl(long double x)
{
    if (x == 0)
        return x;
    return (long double)filc_sin((double)x);
}
double cos(double x) { return filc_cos(x); }
double tan(double x)
{
    double c;
    if (x == 0 || filc_isnan(x))
        return x;
    c = filc_cos(x);
    return filc_sin(x) / c;
}

double atan(double x) { return filc_atan(x); }
double atan2(double y, double x) { return filc_atan2(y, x); }

double asin(double x)
{
    if (x == 0 || filc_isnan(x))
        return x;
    if (filc_fabs(x) > 1) {
        edom();
        return qnan();
    }
    return filc_atan(x / filc_sqrt(1 - x * x));
}

double acos(double x)
{
    if (filc_isnan(x))
        return x;
    if (x == 1)
        return 0;
    if (filc_fabs(x) > 1) {
        edom();
        return qnan();
    }
    return filc_atan2(filc_sqrt(1 - x * x), x);
}

double sinh(double x)
{
    double e;
    if (x == 0 || filc_isnan(x))
        return x;
    e = filc_exp(x);
    return (e - 1 / e) / 2;
}

double cosh(double x)
{
    double e;
    if (x == 0)
        return 1;
    if (filc_isnan(x))
        return x;
    e = filc_exp(x);
    return (e + 1 / e) / 2;
}

double tanh(double x)
{
    double e2;
    if (x == 0 || filc_isnan(x))
        return x;
    e2 = filc_exp(2 * x);
    return (e2 - 1) / (e2 + 1);
}

double hypot(double x, double y) { return filc_hypot(x, y); }

double fmod(double x, double y)
{
    double q;
    if (y == 0 || filc_isnan(x) || filc_isnan(y) || filc_isinf(x)) {
        edom();
        return nnan();
    }
    if (filc_isinf(y))
        return x;
    q = filc_trunc(x / y);
    return x - q * y;
}

double remainder(double x, double y)
{
    double q;
    if (y == 0 || filc_isnan(x) || filc_isnan(y) || filc_isinf(x)) {
        edom();
        return nnan();
    }
    q = filc_rint(x / y);
    return x - q * y;
}

double copysign(double x, double y) { return filc_copysign(x, y); }

double fdim(double x, double y)
{
    if (filc_isnan(x))
        return x;
    if (filc_isnan(y))
        return y;
    return x > y ? x - y : 0;
}

double fmax(double x, double y)
{
    if (filc_isnan(x))
        return y;
    if (filc_isnan(y))
        return x;
    return x > y ? x : y;
}

double fmin(double x, double y)
{
    if (filc_isnan(x))
        return y;
    if (filc_isnan(y))
        return x;
    return x < y ? x : y;
}

double fma(double a, double b, double c)
{
    dd p = smul(a, b);
    dd s = two(p.hi, c);
    return (s.hi + (s.lo + p.lo));
}

double frexp(double x, int *exp)
{
    return filc_frexp(x, exp);
}

double ldexp(double x, int n) { return filc_scalbn(x, n); }
double scalbn(double x, int n) { return filc_scalbn(x, n); }

double modf(double x, double *iptr)
{
    double t = filc_trunc(x);
    *iptr = t;
    if (filc_isnan(x))
        return x;
    return x - t;
}

int ilogb(double x)
{
    int e = 0;
    if (x == 0) {
        edom();
        return -2147483647 - 1;
    }
    if (filc_isinf(x)) {
        edom();
        return 2147483647;
    }
    if (filc_isnan(x)) {
        edom();
        return -2147483647 - 1;
    }
    filc_frexp(filc_fabs(x), &e);
    return e - 1;
}

double logb(double x)
{
    int e = ilogb(x);
    if (x == 0)
        return ninf();
    if (filc_isinf(x))
        return pinf();
    if (filc_isnan(x))
        return x;
    return (double)e;
}

double nextafter(double x, double y)
{
    unsigned long long u;
    int neg, up;

    if (filc_isnan(x) || filc_isnan(y))
        return qnan();
    if (x == y)
        return y;
    u = dbits(x);
    if (x == 0) {
        u = y > 0 ? 1ULL : 0x8000000000000001ULL;
        return dfrom(u);
    }
    neg = (u >> 63) != 0;
    if (!neg && !filc_neg(y))
        up = dbits(y) > u;
    else if (neg && filc_neg(y))
        up = dbits(y) < u;
    else
        up = !filc_neg(y);
    /* Positive magnitudes grow as the word grows. Negative magnitudes
     * grow as the word shrinks. */
    if (up == neg)
        u--;
    else
        u++;
    return dfrom(u);
}

double erf(double x)
{
    dd z, z2, term, sum;
    int k, neg;

    if (x == 0 || filc_isnan(x))
        return x;
    neg = x < 0;
    if (neg)
        x = -x;
    if (x > 6)
        return neg ? -1.0 : 1.0;
    z = dd_set(x, 0);
    z2 = dmul(z, z);
    term = z;
    sum = z;
    for (k = 1; k < 30; k++) {
        term = dmul(term, z2);
        term = dmuld(term, 1.0 / (double)k);
        if (k & 1)
            sum = dsub(sum, dmuld(term, 1.0 / (double)(2 * k + 1)));
        else
            sum = dsum(sum, dmuld(term, 1.0 / (double)(2 * k + 1)));
    }
    x = dd_d(sum) * 0x1.20dd750429b6dp+0;
    return neg ? -x : x;
}

double erfc(double x)
{
    if (x == 0)
        return 1;
    if (filc_isnan(x))
        return x;
    return 1 - erf(x);
}

double tgamma(double x)
{
    int n, i;
    double r;

    if (filc_isnan(x))
        return x;
    if (x == 1.0 || x == 2.0)
        return 1;
    if (!filc_neg(x) && dbits(x) > 0x4000000000000000ULL
        && dbits(x) < 0x4035000000000000ULL && x == filc_trunc(x)) {
        n = (int)x;
        r = 1;
        for (i = 2; i < n; i++)
            r *= (double)i;
        return r;
    }
    if (x <= 0 && x == filc_trunc(x)) {
        edom();
        return nnan();
    }
    edom();
    return qnan();
}

double lgamma(double x)
{
    if (x == 1 || x == 2)
        return 0;
    if (!filc_neg(x) && dbits(x) > 0x4000000000000000ULL
        && dbits(x) < 0x4035000000000000ULL && x == filc_trunc(x))
        return filc_log(tgamma(x));
    edom();
    return qnan();
}

int __isnan(double x) { return filc_isnan(x); }
int __isnanf(float x) { return x != x; }
int __isnanl(long double x) { return x != x; }

int __isinf(double x) { return filc_isinf(x); }
int __isinff(float x)
{
    unsigned u = fbits(x);
    return (u & 0x7fffffffu) == 0x7f800000u;
}
int __isinfl(long double x)
{
    union { long double d; unsigned char b[16]; } v;
    unsigned exp;
    int i, frac;
    v.d = x;
    exp = (unsigned)v.b[8] | ((unsigned)v.b[9] << 8);
    exp &= 0x7fff;
    frac = 0;
    for (i = 0; i < 8; i++)
        if (v.b[i])
            frac = 1;
    return exp == 0x7fff && !frac;
}

int __signbit(double x) { return (dbits(x) >> 63) != 0; }
int __signbitf(float x) { return (fbits(x) >> 31) != 0; }
int __signbitl(long double x)
{
    union { long double d; unsigned char b[16]; } v;
    v.d = x;
    return (v.b[9] & 0x80) != 0;
}

static int class_d(double x)
{
    unsigned long long u = dbits(x);
    int exp = (int)((u >> 52) & 0x7ff);
    unsigned long long frac = u & 0x000fffffffffffffULL;
    if (exp == 0x7ff)
        return frac ? 0 : 1;
    if (exp == 0)
        return frac ? 3 : 2;
    return 4;
}

int __fpclassify(double x) { return class_d(x); }
int __fpclassifyf(float x)
{
    unsigned u = fbits(x);
    int exp = (int)((u >> 23) & 0xff);
    unsigned frac = u & 0x7fffffu;
    if (exp == 0xff)
        return frac ? 0 : 1;
    if (exp == 0)
        return frac ? 3 : 2;
    return 4;
}
int __fpclassifyl(long double x)
{
    union { long double d; unsigned char b[16]; } v;
    unsigned exp;
    int i, frac;
    v.d = x;
    exp = (unsigned)v.b[8] | ((unsigned)v.b[9] << 8);
    exp &= 0x7fff;
    frac = 0;
    for (i = 0; i < 8; i++)
        if (v.b[i])
            frac = 1;
    if (exp == 0x7fff)
        return frac ? 0 : 1;
    if (exp == 0)
        return frac ? 3 : 2;
    return 4;
}

int __finite(double x) { return !filc_isnan(x) && !filc_isinf(x); }
int __finitef(float x) { return !__isnanf(x) && !__isinff(x); }
int __finitel(long double x) { return !__isnanl(x) && !__isinfl(x); }

int fegetround(void)
{
    unsigned short cw;
    filc_hw_fnstcw(&cw);
    return (int)(cw & 0x0c00);
}

int fesetround(int mode)
{
    unsigned mx;
    unsigned short cw;

    if (mode != 0 && mode != 0x400 && mode != 0x800 && mode != 0xc00)
        return 1;
    filc_hw_stmxcsr(&mx);
    filc_hw_fnstcw(&cw);
    mx = (mx & ~0x6000u) | ((unsigned)mode << 3);
    cw = (unsigned short)((cw & (unsigned short)~0x0c00) | (unsigned short)mode);
    filc_hw_ldmxcsr(&mx);
    filc_hw_fldcw(&cw);
    return 0;
}

int fetestexcept(int excepts)
{
    unsigned mx;
    filc_hw_stmxcsr(&mx);
    return (int)((mx | filc_hw_fnstsw()) & (unsigned)excepts & 0x3fu);
}

int feclearexcept(int excepts)
{
    unsigned mx;
    unsigned int env[8];
    unsigned short sw;

    excepts &= 0x3f;
    filc_hw_stmxcsr(&mx);
    mx &= ~(unsigned)excepts;
    filc_hw_ldmxcsr(&mx);
    filc_hw_fnstenv(env);
    sw = (unsigned short)env[1];
    sw = (unsigned short)(sw & (unsigned short)~excepts);
    env[1] = sw;
    filc_hw_fldenv(env);
    return 0;
}

int feraiseexcept(int excepts)
{
    unsigned mx;
    unsigned int env[8];
    unsigned short sw;

    excepts &= 0x3f;
    filc_hw_stmxcsr(&mx);
    mx |= (unsigned)excepts;
    filc_hw_ldmxcsr(&mx);
    filc_hw_fnstenv(env);
    sw = (unsigned short)env[1];
    sw = (unsigned short)(sw | (unsigned short)excepts);
    env[1] = sw;
    filc_hw_fldenv(env);
    return 0;
}

double creal(double_complex z) { return z.re; }
double cimag(double_complex z) { return z.im; }
float crealf(float_complex z) { return z.re; }
float cimagf(float_complex z) { return z.im; }
long double creall(long_double_complex z) { return z.re; }
long double cimagl(long_double_complex z) { return z.im; }

double_complex conj(double_complex z)
{
    z.im = -z.im;
    return z;
}

double cabs(double_complex z) { return filc_hypot(z.re, z.im); }

double carg(double_complex z) { return filc_atan2(z.im, z.re); }

double_complex csqrt(double_complex z)
{
    double x = z.re;
    double y = z.im;
    double r, a, b;
    double_complex o;

    /* Sign bit, not x >= 0: -filc drops some constant operands. */
    if ((dbits(y) << 1) == 0) {
        if (!filc_neg(x) || (dbits(x) << 1) == 0) {
            o.re = filc_sqrt(x);
            o.im = y;
            return o;
        }
        o.re = 0;
        o.im = filc_copysign(filc_sqrt(-x), y);
        return o;
    }
    r = filc_hypot(x, y);
    a = filc_sqrt((r + x) * 0.5);
    b = filc_sqrt((r - x) * 0.5);
    if (filc_neg(y))
        b = -b;
    o.re = a;
    o.im = b;
    return o;
}

double_complex cexp(double_complex z)
{
    double e = filc_exp(z.re);
    double_complex o;
    o.re = e * filc_cos(z.im);
    o.im = e * filc_sin(z.im);
    return o;
}

double_complex cpow(double_complex a, double_complex b)
{
    double_complex o;
    double_complex lg;
    double_complex pr;

    if (a.im == 0 && b.im == 0) {
        o.re = filc_pow(a.re, b.re);
        o.im = a.re < 0 && !filc_isint(b.re) ? 0 : 0;
        if (a.re < 0 && !filc_isint(b.re)) {
            o.re = nnan();
            o.im = nnan();
        }
        return o;
    }
    lg.re = filc_log(filc_hypot(a.re, a.im));
    lg.im = filc_atan2(a.im, a.re);
    pr.re = b.re * lg.re - b.im * lg.im;
    pr.im = b.re * lg.im + b.im * lg.re;
    return cexp(pr);
}

double acosh(double x)
{
    if (filc_isnan(x))
        return x;
    if (filc_neg(x) || dbits(x) < 0x3ff0000000000000ULL) {
        edom();
        return nnan();
    }
    if (dbits(x) == 0x3ff0000000000000ULL)
        return 0;
    if (filc_isinf(x))
        return pinf();
    return filc_log(x + filc_sqrt(x * x - 1));
}

double asinh(double x)
{
    int neg;

    if (x == 0 || filc_isnan(x) || filc_isinf(x))
        return x;
    neg = filc_neg(x);
    if (neg)
        x = -x;
    x = filc_log(x + filc_sqrt(x * x + 1));
    return neg ? -x : x;
}

double atanh(double x)
{
    int neg;

    if (x == 0 || filc_isnan(x))
        return x;
    neg = filc_neg(x);
    if (neg)
        x = -x;
    if (dbits(x) > 0x3ff0000000000000ULL) {
        edom();
        return nnan();
    }
    if (dbits(x) == 0x3ff0000000000000ULL) {
        erange();
        return neg ? ninf() : pinf();
    }
    x = 0.5 * filc_log((1 + x) / (1 - x));
    return neg ? -x : x;
}

double exp2(double x)
{
    int n;

    if (filc_isnan(x))
        return x;
    if (filc_isinf(x)) {
        if (filc_neg(x))
            return 0;
        erange();
        return pinf();
    }
    if (filc_isint(x) && dbits(filc_fabs(x)) < 0x4090000000000000ULL) {
        n = (int)x;
        if (n >= 1024) {
            erange();
            return pinf();
        }
        if (n <= -1075) {
            erange();
            return 0;
        }
        return filc_scalbn(1.0, n);
    }
    return filc_exp(x * 0x1.62e42fefa39efp-1);
}

double scalbln(double x, long n)
{
    if (n > 20000)
        n = 20000;
    if (n < -20000)
        n = -20000;
    return filc_scalbn(x, (int)n);
}

long long llround(double x)
{
    return (long long)filc_round(x);
}

double remquo(double x, double y, int *quo)
{
    double n, r;
    long k;

    if ((dbits(y) << 1) == 0 || filc_isnan(x) || filc_isnan(y) || filc_isinf(x)) {
        edom();
        return nnan();
    }
    n = filc_rint(x / y);
    r = x - n * y;
    k = (long)n;
    if (k < 0)
        k = -k;
    *quo = (int)(k & 7);
    if (filc_neg(n))
        *quo = -*quo;
    return r;
}

double nan(const char *tagp)
{
    if (tagp) {
        while (*tagp)
            tagp++;
    }
    return qnan();
}

double nexttoward(double x, long double y)
{
    return nextafter(x, (double)y);
}

struct filc_fe {
    unsigned mx;
    unsigned short cw;
    unsigned short sw;
    unsigned rest[6];
};

static void filc_fe_save(unsigned *mx, unsigned short *cw, unsigned short *sw)
{
    unsigned int env[8];

    filc_hw_stmxcsr(mx);
    filc_hw_fnstcw(cw);
    filc_hw_fnstenv(env);
    *sw = (unsigned short)env[1];
}

static void filc_fe_load(unsigned mx, unsigned short cw, unsigned short sw)
{
    unsigned int env[8];

    filc_hw_fnstenv(env);
    env[0] = cw;
    env[1] = sw;
    filc_hw_fldenv(env);
    filc_hw_fldcw(&cw);
    filc_hw_ldmxcsr(&mx);
}

static int filc_fe_dfl(const void *envp)
{
    return (unsigned long)envp == ~(unsigned long)0;
}

int fegetenv(void *envp)
{
    struct filc_fe *e = envp;
    int i;

    filc_fe_save(&e->mx, &e->cw, &e->sw);
    for (i = 0; i < 6; i++)
        e->rest[i] = 0;
    return 0;
}

int fesetenv(const void *envp)
{
    const struct filc_fe *e = envp;

    if (filc_fe_dfl(envp)) {
        filc_fe_load(0x1f80u, 0x37f, 0);
        return 0;
    }
    filc_fe_load(e->mx, e->cw, e->sw);
    return 0;
}

int feholdexcept(void *envp)
{
    unsigned mx;
    unsigned short cw, sw;

    fegetenv(envp);
    filc_fe_save(&mx, &cw, &sw);
    mx = (mx & ~0x3fu) | 0x1f80u;
    cw = (unsigned short)(cw | 0x3f);
    sw = (unsigned short)(sw & (unsigned short)~0x3f);
    filc_fe_load(mx, cw, sw);
    return 0;
}

int feupdateenv(const void *envp)
{
    int raised = fetestexcept(0x3f);

    fesetenv(envp);
    if (raised)
        feraiseexcept(raised);
    return 0;
}

int fegetexceptflag(void *flagp, int excepts)
{
    unsigned short *p = flagp;

    *p = (unsigned short)fetestexcept(excepts);
    return 0;
}

int fesetexceptflag(const void *flagp, int excepts)
{
    const unsigned short *p = flagp;
    unsigned bits, mx;
    unsigned int env[8];
    unsigned short sw;

    excepts &= 0x3f;
    bits = (unsigned)(*p) & (unsigned)excepts;
    filc_hw_stmxcsr(&mx);
    mx = (mx & ~(unsigned)excepts) | bits;
    filc_hw_ldmxcsr(&mx);
    filc_hw_fnstenv(env);
    sw = (unsigned short)env[1];
    sw = (unsigned short)((sw & (unsigned short)~excepts) | (unsigned short)bits);
    env[1] = sw;
    filc_hw_fldenv(env);
    return 0;
}

static double_complex filc_cpack(double re, double im)
{
    double_complex z;

    z.re = re;
    z.im = im;
    return z;
}

double_complex csin(double_complex z)
{
    return filc_cpack(filc_sin(z.re) * cosh(z.im), filc_cos(z.re) * sinh(z.im));
}

double_complex ccos(double_complex z)
{
    return filc_cpack(filc_cos(z.re) * cosh(z.im), -filc_sin(z.re) * sinh(z.im));
}

double_complex ctan(double_complex z)
{
    double_complex s = csin(z);
    double_complex c = ccos(z);
    double d = c.re * c.re + c.im * c.im;

    return filc_cpack((s.re * c.re + s.im * c.im) / d,
        (s.im * c.re - s.re * c.im) / d);
}

double_complex csinh(double_complex z)
{
    return filc_cpack(sinh(z.re) * filc_cos(z.im), cosh(z.re) * filc_sin(z.im));
}

double_complex ccosh(double_complex z)
{
    return filc_cpack(cosh(z.re) * filc_cos(z.im), sinh(z.re) * filc_sin(z.im));
}

double_complex ctanh(double_complex z)
{
    double_complex s = csinh(z);
    double_complex c = ccosh(z);
    double d = c.re * c.re + c.im * c.im;

    return filc_cpack((s.re * c.re + s.im * c.im) / d,
        (s.im * c.re - s.re * c.im) / d);
}

double_complex clog(double_complex z)
{
    double_complex o;

    if ((dbits(z.re) << 1) == 0 && (dbits(z.im) << 1) == 0) {
        erange();
        o.re = ninf();
        o.im = filc_atan2(z.im, z.re);
        return o;
    }
    o.re = filc_log(filc_hypot(z.re, z.im));
    o.im = filc_atan2(z.im, z.re);
    return o;
}

double_complex casin(double_complex z)
{
    double_complex i, w, s, p;

    i = filc_cpack(0, 1);
    w = filc_cpack(1 - (z.re * z.re - z.im * z.im), -(2 * z.re * z.im));
    s = csqrt(w);
    p = filc_cpack(i.re * z.re - i.im * z.im, i.re * z.im + i.im * z.re);
    p.re += s.re;
    p.im += s.im;
    p = clog(p);
    return filc_cpack(p.im, -p.re);
}

double_complex cacos(double_complex z)
{
    double_complex a = casin(z);

    return filc_cpack(dfrom(0x3ff921fb54442d18ULL) - a.re, -a.im);
}

double_complex catan(double_complex z)
{
    double_complex num, den, q, w;

    num = filc_cpack(-z.im, 1 + z.re);
    den = filc_cpack(z.im, 1 - z.re);
    q = filc_cpack(num.re * den.re + num.im * den.im,
        num.im * den.re - num.re * den.im);
    q.re /= den.re * den.re + den.im * den.im;
    q.im /= den.re * den.re + den.im * den.im;
    w = clog(q);
    return filc_cpack(0.5 * w.im, -0.5 * w.re);
}

double_complex casinh(double_complex z)
{
    double_complex w;

    w = filc_cpack(-z.im, z.re);
    w = casin(w);
    return filc_cpack(w.im, -w.re);
}

double_complex cacosh(double_complex z)
{
    double_complex w = cacos(z);

    return filc_cpack(-w.im, w.re);
}

double_complex catanh(double_complex z)
{
    double_complex w;

    w = filc_cpack(-z.im, z.re);
    w = catan(w);
    return filc_cpack(w.im, -w.re);
}

double_complex cproj(double_complex z)
{
    if (filc_isinf(z.re) || filc_isinf(z.im) || filc_isnan(z.re) || filc_isnan(z.im)) {
        z.re = pinf();
        z.im = filc_copysign(0.0, z.im);
    }
    return z;
}
float acosf(float x) { return (float)acos((double)x); }
long double acosl(long double x) { return (long double)acos((double)x); }
float asinf(float x) { return (float)asin((double)x); }
long double asinl(long double x) { return (long double)asin((double)x); }
float atanf(float x) { return (float)atan((double)x); }
long double atanl(long double x) { return (long double)atan((double)x); }
float cosf(float x) { return (float)cos((double)x); }
long double cosl(long double x) { return (long double)cos((double)x); }
float tanf(float x) { return (float)tan((double)x); }
long double tanl(long double x) { return (long double)tan((double)x); }
float acoshf(float x) { return (float)acosh((double)x); }
long double acoshl(long double x) { return (long double)acosh((double)x); }
float asinhf(float x) { return (float)asinh((double)x); }
long double asinhl(long double x) { return (long double)asinh((double)x); }
float atanhf(float x) { return (float)atanh((double)x); }
long double atanhl(long double x) { return (long double)atanh((double)x); }
float coshf(float x) { return (float)cosh((double)x); }
long double coshl(long double x) { return (long double)cosh((double)x); }
float sinhf(float x) { return (float)sinh((double)x); }
long double sinhl(long double x) { return (long double)sinh((double)x); }
float tanhf(float x) { return (float)tanh((double)x); }
long double tanhl(long double x) { return (long double)tanh((double)x); }
float expf(float x) { return (float)exp((double)x); }
long double expl(long double x) { return (long double)exp((double)x); }
float exp2f(float x) { return (float)exp2((double)x); }
long double exp2l(long double x) { return (long double)exp2((double)x); }
float expm1f(float x) { return (float)expm1((double)x); }
long double expm1l(long double x) { return (long double)expm1((double)x); }
float logf(float x) { return (float)log((double)x); }
long double logl(long double x) { return (long double)log((double)x); }
float log10f(float x) { return (float)log10((double)x); }
long double log10l(long double x) { return (long double)log10((double)x); }
float log1pf(float x) { return (float)log1p((double)x); }
long double log1pl(long double x) { return (long double)log1p((double)x); }
float log2f(float x) { return (float)log2((double)x); }
long double log2l(long double x) { return (long double)log2((double)x); }
float logbf(float x) { return (float)logb((double)x); }
long double logbl(long double x) { return (long double)logb((double)x); }
float cbrtf(float x) { return (float)cbrt((double)x); }
long double cbrtl(long double x) { return (long double)cbrt((double)x); }
long double fabsl(long double x) { return (long double)fabs((double)x); }
float erff(float x) { return (float)erf((double)x); }
long double erfl(long double x) { return (long double)erf((double)x); }
float erfcf(float x) { return (float)erfc((double)x); }
long double erfcl(long double x) { return (long double)erfc((double)x); }
float lgammaf(float x) { return (float)lgamma((double)x); }
long double lgammal(long double x) { return (long double)lgamma((double)x); }
float tgammaf(float x) { return (float)tgamma((double)x); }
long double tgammal(long double x) { return (long double)tgamma((double)x); }
float ceilf(float x) { return (float)ceil((double)x); }
long double ceill(long double x) { return (long double)ceil((double)x); }
float floorf(float x) { return (float)floor((double)x); }
long double floorl(long double x) { return (long double)floor((double)x); }
float nearbyintf(float x) { return (float)nearbyint((double)x); }
long double nearbyintl(long double x) { return (long double)nearbyint((double)x); }
float rintf(float x) { return (float)rint((double)x); }
long double rintl(long double x) { return (long double)rint((double)x); }
float roundf(float x) { return (float)round((double)x); }
long double roundl(long double x) { return (long double)round((double)x); }
float truncf(float x) { return (float)trunc((double)x); }
long double truncl(long double x) { return (long double)trunc((double)x); }
float atan2f(float x, float y) { return (float)atan2((double)x, (double)y); }
long double atan2l(long double x, long double y) { return (long double)atan2((double)x, (double)y); }
float hypotf(float x, float y) { return (float)hypot((double)x, (double)y); }
long double hypotl(long double x, long double y) { return (long double)hypot((double)x, (double)y); }
float powf(float x, float y) { return (float)pow((double)x, (double)y); }
long double powl(long double x, long double y) { return (long double)pow((double)x, (double)y); }
float fmodf(float x, float y) { return (float)fmod((double)x, (double)y); }
long double fmodl(long double x, long double y) { return (long double)fmod((double)x, (double)y); }
float remainderf(float x, float y) { return (float)remainder((double)x, (double)y); }
long double remainderl(long double x, long double y) { return (long double)remainder((double)x, (double)y); }
float copysignf(float x, float y) { return (float)copysign((double)x, (double)y); }
long double copysignl(long double x, long double y) { return (long double)copysign((double)x, (double)y); }
float nextafterf(float x, float y) { return (float)nextafter((double)x, (double)y); }
long double nextafterl(long double x, long double y) { return (long double)nextafter((double)x, (double)y); }
float fdimf(float x, float y) { return (float)fdim((double)x, (double)y); }
long double fdiml(long double x, long double y) { return (long double)fdim((double)x, (double)y); }
float fmaxf(float x, float y) { return (float)fmax((double)x, (double)y); }
long double fmaxl(long double x, long double y) { return (long double)fmax((double)x, (double)y); }
float fminf(float x, float y) { return (float)fmin((double)x, (double)y); }
long double fminl(long double x, long double y) { return (long double)fmin((double)x, (double)y); }
float fmaf(float x, float y, float z) { return (float)fma((double)x, (double)y, (double)z); }
long double fmal(long double x, long double y, long double z) { return (long double)fma((double)x, (double)y, (double)z); }
float scalbnf(float x, int n) { return (float)scalbn((double)x, n); }
long double scalbnl(long double x, int n) { return (long double)scalbn((double)x, n); }
float ldexpf(float x, int n) { return (float)ldexp((double)x, n); }
long double ldexpl(long double x, int n) { return (long double)ldexp((double)x, n); }
float scalblnf(float x, long n) { return (float)scalbln((double)x, n); }
long double scalblnl(long double x, long n) { return (long double)scalbln((double)x, n); }
float frexpf(float x, int *e) { return (float)frexp((double)x, e); }
long double frexpl(long double x, int *e) { return (long double)frexp((double)x, e); }
float modff(float x, float *ip) { double d; float r = (float)modf((double)x, &d); *ip = (float)d; return r; }
long double modfl(long double x, long double *ip) { double d; long double r = (long double)modf((double)x, &d); *ip = (long double)d; return r; }
float remquof(float x, float y, int *q) { return (float)remquo((double)x, (double)y, q); }
long double remquol(long double x, long double y, int *q) { return (long double)remquo((double)x, (double)y, q); }
int ilogbf(float x) { return ilogb((double)x); }
int ilogbl(long double x) { return ilogb((double)x); }
long lrintf(float x) { return lrint((double)x); }
long lrintl(long double x) { return lrint((double)x); }
long lroundf(float x) { return lround((double)x); }
long lroundl(long double x) { return lround((double)x); }
long long llrintf(float x) { return llrint((double)x); }
long long llrintl(long double x) { return llrint((double)x); }
long long llroundf(float x) { return llround((double)x); }
long long llroundl(long double x) { return llround((double)x); }
float nanf(const char *tagp) { return (float)nan(tagp); }
long double nanl(const char *tagp) { return (long double)nan(tagp); }
float nexttowardf(float x, long double y) { return (float)nextafter((double)x, (double)y); }
long double nexttowardl(long double x, long double y) { return (long double)nextafter((double)x, (double)y); }
float cabsf(float_complex z) { double_complex d; d.re = z.re; d.im = z.im; return (float)cabs(d); }
long double cabsl(long_double_complex z) { double_complex d; d.re = (double)z.re; d.im = (double)z.im; return (long double)cabs(d); }
float cargf(float_complex z) { double_complex d; d.re = z.re; d.im = z.im; return (float)carg(d); }
long double cargl(long_double_complex z) { double_complex d; d.re = (double)z.re; d.im = (double)z.im; return (long double)carg(d); }
float_complex conjf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = conj(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex conjl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = conj(d); o.re = r.re; o.im = r.im; return o; }
float_complex csqrtf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = csqrt(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex csqrtl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = csqrt(d); o.re = r.re; o.im = r.im; return o; }
float_complex cexpf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = cexp(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex cexpl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = cexp(d); o.re = r.re; o.im = r.im; return o; }
float_complex csinf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = csin(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex csinl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = csin(d); o.re = r.re; o.im = r.im; return o; }
float_complex ccosf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = ccos(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex ccosl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = ccos(d); o.re = r.re; o.im = r.im; return o; }
float_complex ctanf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = ctan(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex ctanl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = ctan(d); o.re = r.re; o.im = r.im; return o; }
float_complex csinhf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = csinh(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex csinhl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = csinh(d); o.re = r.re; o.im = r.im; return o; }
float_complex ccoshf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = ccosh(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex ccoshl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = ccosh(d); o.re = r.re; o.im = r.im; return o; }
float_complex ctanhf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = ctanh(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex ctanhl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = ctanh(d); o.re = r.re; o.im = r.im; return o; }
float_complex clogf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = clog(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex clogl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = clog(d); o.re = r.re; o.im = r.im; return o; }
float_complex casinf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = casin(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex casinl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = casin(d); o.re = r.re; o.im = r.im; return o; }
float_complex cacosf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = cacos(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex cacosl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = cacos(d); o.re = r.re; o.im = r.im; return o; }
float_complex catanf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = catan(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex catanl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = catan(d); o.re = r.re; o.im = r.im; return o; }
float_complex casinhf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = casinh(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex casinhl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = casinh(d); o.re = r.re; o.im = r.im; return o; }
float_complex cacoshf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = cacosh(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex cacoshl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = cacosh(d); o.re = r.re; o.im = r.im; return o; }
float_complex catanhf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = catanh(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex catanhl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = catanh(d); o.re = r.re; o.im = r.im; return o; }
float_complex cprojf(float_complex z) { double_complex d, r; float_complex o; d.re = z.re; d.im = z.im; r = cproj(d); o.re = (float)r.re; o.im = (float)r.im; return o; }
long_double_complex cprojl(long_double_complex z) { double_complex d, r; long_double_complex o; d.re = (double)z.re; d.im = (double)z.im; r = cproj(d); o.re = r.re; o.im = r.im; return o; }
float_complex cpowf(float_complex a, float_complex b) {
    double_complex da, db, r; float_complex o;
    da.re = a.re; da.im = a.im; db.re = b.re; db.im = b.im;
    r = cpow(da, db); o.re = (float)r.re; o.im = (float)r.im; return o;
}
long_double_complex cpowl(long_double_complex a, long_double_complex b) {
    double_complex da, db, r; long_double_complex o;
    da.re = (double)a.re; da.im = (double)a.im; db.re = (double)b.re; db.im = (double)b.im;
    r = cpow(da, db); o.re = r.re; o.im = r.im; return o;
}

