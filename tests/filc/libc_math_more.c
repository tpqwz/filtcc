#include <complex.h>
#include <errno.h>
#include <fenv.h>
#include <math.h>
#include <unistd.h>

static double V(double x)
{
    volatile double y = x;
    return y;
}

static int eq(double x, unsigned long long u)
{
    union { double d; unsigned long long u; } v;
    v.d = x;
    return v.u == u;
}

static int isnan_bits(double x)
{
    unsigned long long u;
    union { double d; unsigned long long u; } v;
    v.d = x;
    u = v.u & 0x7fffffffffffffffULL;
    return u > 0x7ff0000000000000ULL;
}

int main(void)
{
    int q = 99;
    double_complex z, w;
    float_complex fz;
    fexcept_t fl;
    fenv_t env;
    volatile float f;

    errno = 7;
    if (acosh(V(1)) != 0 || errno != 7)
        return 2;
    errno = 7;
    if (!isnan_bits(acosh(V(0))) || errno != 33)
        return 3;
    errno = 7;
    if (asinh(V(0)) != 0 || atanh(V(0)) != 0 || errno != 7)
        return 4;
    errno = 7;
    if (!isnan_bits(atanh(V(2))) || errno != 33)
        return 5;
    errno = 7;
    if (exp2(V(3)) != 8 || errno != 7)
        return 6;
    errno = 7;
    if (scalbln(V(1.5), 2) != 6 || errno != 7)
        return 7;
    errno = 7;
    if (!eq(remquo(V(5.5), V(2), &q), 0xbfe0000000000000ULL) || q != 3
        || errno != 7)
        return 8;
    errno = 7;
    if (!eq(nan(""), 0x7ff8000000000000ULL) || errno != 7)
        return 9;
    errno = 7;
    if (!eq(nexttoward(V(1), 2.0L), 0x3ff0000000000001ULL) || errno != 7)
        return 10;
    errno = 7;
    if (llround(V(-1.5)) != -2 || errno != 7)
        return 11;
    f = 1;
    errno = 7;
    if (acosf(f) != 0 || exp2f(3.0f) != 8.0f || llroundf(-1.5f) != -2
        || errno != 7)
        return 12;
    errno = 7;
    if (acosl(1.0L) != 0 || exp2l(3.0L) != 8.0L || errno != 7)
        return 13;

    z.re = 0;
    z.im = 0;
    errno = 7;
    w = csin(z);
    if (w.re != 0 || w.im != 0 || errno != 7)
        return 14;
    w = ccos(z);
    if (w.re != 1 || w.im != 0)
        return 15;
    w = ctan(z);
    if (w.re != 0 || w.im != 0)
        return 16;
    z.re = -1;
    z.im = 0;
    errno = 7;
    w = clog(z);
    if (!eq(w.re, 0) || !eq(w.im, 0x400921fb54442d18ULL) || errno != 7)
        return 17;
    z.re = 0;
    z.im = 0;
    w = casin(z);
    if (w.re != 0 || w.im != 0)
        return 18;
    z.re = 1;
    w = cacos(z);
    if (w.re != 0 || w.im != 0)
        return 19;
    z.re = 0;
    w = catan(z);
    if (w.re != 0 || w.im != 0)
        return 20;
    w = casinh(z);
    if (w.re != 0 || w.im != 0)
        return 21;
    z.re = 1;
    w = cacosh(z);
    if (w.re != 0 || w.im != 0)
        return 22;
    z.re = 0;
    w = catanh(z);
    if (w.re != 0 || w.im != 0)
        return 23;
    z.re = 1;
    z.im = 2;
    w = cproj(z);
    if (w.re != 1 || w.im != 2)
        return 24;
    fz.re = 0;
    fz.im = 0;
    fz = csinf(fz);
    if (fz.re != 0 || fz.im != 0)
        return 25;

    if (feclearexcept(FE_ALL_EXCEPT) != 0)
        return 26;
    if (feraiseexcept(FE_INEXACT) != 0)
        return 27;
    if (fegetexceptflag(&fl, FE_ALL_EXCEPT) != 0 || fl != FE_INEXACT)
        return 28;
    if (fegetenv(&env) != 0)
        return 29;
    if (fesetround(FE_UPWARD) != 0 || feraiseexcept(FE_DIVBYZERO) != 0)
        return 30;
    if (fesetenv(&env) != 0 || fegetround() != FE_TONEAREST
        || fetestexcept(FE_ALL_EXCEPT) != FE_INEXACT)
        return 31;
    if (fesetround(FE_UPWARD) != 0 || feholdexcept(&env) != 0)
        return 32;
    if (fegetround() != FE_UPWARD || fetestexcept(FE_ALL_EXCEPT) != 0)
        return 33;
    if (fesetround(FE_DOWNWARD) != 0 || feraiseexcept(FE_OVERFLOW) != 0)
        return 34;
    if (feupdateenv(&env) != 0 || fegetround() != FE_UPWARD
        || fetestexcept(FE_ALL_EXCEPT) != (FE_INEXACT | FE_OVERFLOW))
        return 35;
    if (fesetenv(FE_DFL_ENV) != 0 || fegetround() != FE_TONEAREST
        || fetestexcept(FE_ALL_EXCEPT) != 0)
        return 36;
    if (write(1, "ok\n", 3) != 3)
        return 37;
    return 0;
}
