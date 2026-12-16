#include <complex.h>
#include <errno.h>
#include <fenv.h>
#include <math.h>
#include <string.h>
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

static double from(unsigned long long u)
{
    union { double d; unsigned long long u; } v;
    v.u = u;
    return v.d;
}

int main(void)
{
    int ex;
    double ip;
    double_complex z;
    double_complex w;
    volatile float f;
    volatile long double ld;

    errno = 7;
    if (!eq(sqrt(V(4)), 0x4000000000000000ULL) || errno != 7)
        return 2;
    errno = 7;
    if (!eq(sqrt(V(2)), 0x3ff6a09e667f3bcdULL) || errno != 7)
        return 3;
    errno = 7;
    if (!eq(sqrt(V(-1)), 0xfff8000000000000ULL) || errno != 33)
        return 4;
    errno = 7;
    if (!eq(fabs(V(-2.5)), 0x4004000000000000ULL) || errno != 7)
        return 5;
    errno = 7;
    if (!eq(ceil(V(1.2)), 0x4000000000000000ULL)
        || !eq(ceil(V(-1.2)), 0xbff0000000000000ULL) || errno != 7)
        return 6;
    errno = 7;
    if (!eq(floor(V(1.2)), 0x3ff0000000000000ULL)
        || !eq(floor(V(-1.2)), 0xc000000000000000ULL) || errno != 7)
        return 7;
    errno = 7;
    if (!eq(trunc(V(-1.8)), 0xbff0000000000000ULL) || errno != 7)
        return 8;
    errno = 7;
    if (!eq(round(V(1.5)), 0x4000000000000000ULL)
        || !eq(round(V(-1.5)), 0xc000000000000000ULL) || errno != 7)
        return 9;
    errno = 7;
    if (!eq(rint(V(1.5)), 0x4000000000000000ULL)
        || !eq(nearbyint(V(2.5)), 0x4000000000000000ULL) || errno != 7)
        return 10;
    errno = 7;
    if (!eq(exp(V(0)), 0x3ff0000000000000ULL) || errno != 7)
        return 11;
    errno = 7;
    if (!eq(exp(V(1)), 0x4005bf0a8b145769ULL) || errno != 7)
        return 12;
    errno = 7;
    if (!eq(exp(V(1000)), 0x7ff0000000000000ULL) || errno != 34)
        return 13;
    errno = 7;
    if (!eq(log(V(1)), 0) || errno != 7)
        return 14;
    errno = 7;
    if (!eq(log(from(0x4005bf0a8b145769ULL)), 0x3ff0000000000000ULL) || errno != 7)
        return 15;
    errno = 7;
    if (!eq(log(V(0)), 0xfff0000000000000ULL) || errno != 34)
        return 16;
    errno = 7;
    if (!eq(log(V(-1)), 0xfff8000000000000ULL) || errno != 33)
        return 17;
    errno = 7;
    if (!eq(log10(V(100)), 0x4000000000000000ULL) || errno != 7)
        return 18;
    errno = 7;
    if (!eq(log2(V(8)), 0x4008000000000000ULL) || errno != 7)
        return 19;
    errno = 7;
    if (!eq(pow(V(2), V(10)), 0x4090000000000000ULL) || errno != 7)
        return 20;
    errno = 7;
    if (!eq(pow(V(-8), V(1.0 / 3.0)), 0xfff8000000000000ULL) || errno != 33)
        return 21;
    errno = 7;
    if (!eq(atan2(V(0), V(-1)), 0x400921fb54442d18ULL) || errno != 7)
        return 22;
    errno = 7;
    if (!eq(hypot(V(3), V(4)), 0x4014000000000000ULL) || errno != 7)
        return 23;
    errno = 7;
    if (!eq(fmod(V(5.5), V(2)), 0x3ff8000000000000ULL) || errno != 7)
        return 24;
    errno = 7;
    if (!eq(fmin(V(1), V(-2)), 0xc000000000000000ULL) || errno != 7)
        return 25;
    errno = 7;
    if (!eq(fmax(V(1), from(0x7ff8000000000000ULL)), 0x3ff0000000000000ULL)
        || errno != 7)
        return 26;
    errno = 7;
    if (!eq(copysign(V(2), V(-1)), 0xc000000000000000ULL)
        || !eq(fdim(V(3), V(1)), 0x4000000000000000ULL)
        || !eq(fma(V(2), V(3), V(4)), 0x4024000000000000ULL) || errno != 7)
        return 27;
    errno = 7;
    ex = 0;
    if (!eq(frexp(V(12), &ex), 0x3fe8000000000000ULL) || ex != 4 || errno != 7)
        return 28;
    errno = 7;
    if (!eq(ldexp(V(0.75), 3), 0x4018000000000000ULL) || errno != 7)
        return 29;
    errno = 7;
    ip = 0;
    if (!eq(modf(V(3.25), &ip), 0x3fd0000000000000ULL)
        || !eq(ip, 0x4008000000000000ULL) || errno != 7)
        return 30;
    errno = 7;
    if (!eq(cbrt(V(8)), 0x4000000000000000ULL)
        || !eq(expm1(V(0)), 0) || !eq(log1p(V(0)), 0) || errno != 7)
        return 31;
    errno = 7;
    if (!eq(sinh(V(0)), 0) || !eq(cosh(V(0)), 0x3ff0000000000000ULL)
        || !eq(tanh(V(0)), 0) || errno != 7)
        return 32;
    errno = 7;
    if (!eq(asin(V(0)), 0) || !eq(acos(V(1)), 0) || !eq(atan(V(0)), 0)
        || errno != 7)
        return 33;
    errno = 7;
    if (!eq(asin(V(2)), 0x7ff8000000000000ULL) || errno != 33)
        return 34;
    errno = 7;
    if (!eq(erf(V(0)), 0) || !eq(erfc(V(0)), 0x3ff0000000000000ULL)
        || !eq(tgamma(V(1)), 0x3ff0000000000000ULL)
        || !eq(tgamma(V(5)), 0x4038000000000000ULL)
        || !eq(lgamma(V(1)), 0) || errno != 7)
        return 35;
    errno = 7;
    if (ilogb(V(8)) != 3 || !eq(logb(V(8)), 0x4008000000000000ULL)
        || !eq(scalbn(V(1.5), 2), 0x4018000000000000ULL) || errno != 7)
        return 36;
    errno = 7;
    if (!eq(nextafter(V(1), V(2)), 0x3ff0000000000001ULL) || errno != 7)
        return 37;
    errno = 7;
    if (!eq(remainder(V(5.5), V(2)), 0xbfe0000000000000ULL) || errno != 7)
        return 38;
    errno = 7;
    if (lrint(V(2.9)) != 3 || lround(V(-1.5)) != -2 || llrint(V(1.2)) != 1
        || errno != 7)
        return 39;
    errno = 7;
    if (!eq(sin(V(0)), 0) || !eq(cos(V(0)), 0x3ff0000000000000ULL)
        || !eq(tan(V(0)), 0) || errno != 7)
        return 40;
    f = 0;
    errno = 7;
    if (sinf(f) != 0 || errno != 7)
        return 41;
    f = 4;
    errno = 7;
    if (sqrtf(f) != 2.0f || errno != 7)
        return 42;
    ld = 0;
    errno = 7;
    if (sinl(ld) != 0 || errno != 7)
        return 43;
    ld = 4;
    errno = 7;
    if (sqrtl(ld) != 2.0L || errno != 7)
        return 44;
    if (fpclassify(V(0)) != FP_ZERO || fpclassify(from(0x7ff0000000000000ULL)) != FP_INFINITE
        || fpclassify(from(0x7ff8000000000000ULL)) != FP_NAN
        || fpclassify(V(1)) != FP_NORMAL)
        return 45;
    if (!isnan(from(0x7ff8000000000000ULL)) || !isinf(from(0x7ff0000000000000ULL))
        || !signbit(V(-1.0)) || signbit(V(1.0)))
        return 46;
    z.re = 3;
    z.im = 4;
    errno = 7;
    if (creal(z) != 3 || cimag(z) != 4 || errno != 7)
        return 47;
    w = conj(z);
    if (creal(w) != 3 || cimag(w) != -4)
        return 48;
    errno = 7;
    if (!eq(cabs(z), 0x4014000000000000ULL) || errno != 7)
        return 49;
    z.re = -1;
    z.im = 0;
    errno = 7;
    if (!eq(carg(z), 0x400921fb54442d18ULL) || errno != 7)
        return 50;
    w = csqrt(z);
    if (creal(w) != 0 || cimag(w) != 1)
        return 51;
    z.re = 0;
    z.im = 0;
    w = cexp(z);
    if (creal(w) != 1 || cimag(w) != 0)
        return 52;
    z.re = 2;
    z.im = 0;
    w.re = 10;
    w.im = 0;
    errno = 7;
    w = cpow(z, w);
    if (!eq(creal(w), 0x4090000000000000ULL) || cimag(w) != 0 || errno != 7)
        return 53;
    if (math_errhandling != (MATH_ERRNO | MATH_ERREXCEPT))
        return 54;
    if (fegetround() != FE_TONEAREST)
        return 55;
    if (fesetround(FE_UPWARD) != 0 || fegetround() != FE_UPWARD)
        return 56;
    if (fesetround(FE_TONEAREST) != 0 || fegetround() != FE_TONEAREST)
        return 57;
    if (feclearexcept(FE_ALL_EXCEPT) != 0 || fetestexcept(FE_ALL_EXCEPT) != 0)
        return 58;
    if (feraiseexcept(FE_INEXACT) != 0 || fetestexcept(FE_INEXACT) != FE_INEXACT)
        return 59;
    if (feclearexcept(FE_INEXACT) != 0 || fetestexcept(FE_ALL_EXCEPT) != 0)
        return 60;
    if (write(1, "ok\n", 3) != 3)
        return 61;
    return 0;
}
