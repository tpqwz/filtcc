#ifndef _COMPLEX_H
#define _COMPLEX_H
/* tcc rejects the _Complex keyword. These structs are the SysV
 * complex values: two floats share one SSE register, two doubles
 * travel in xmm0 and xmm1, and two long doubles travel in memory.
 * Copyright (c) 2026 TPQWZ. LGPL-2.1-or-later.
 */
typedef struct { float re, im; } float_complex;
typedef struct { double re, im; } double_complex;
typedef struct { long double re, im; } long_double_complex;

double creal(double_complex z);
double cimag(double_complex z);
double_complex conj(double_complex z);
double cabs(double_complex z);
double carg(double_complex z);
double_complex csqrt(double_complex z);
double_complex cexp(double_complex z);
double_complex cpow(double_complex a, double_complex b);
float crealf(float_complex z);
float cimagf(float_complex z);
long double creall(long_double_complex z);
long double cimagl(long_double_complex z);

double_complex csin(double_complex z);
double_complex ccos(double_complex z);
double_complex ctan(double_complex z);
double_complex csinh(double_complex z);
double_complex ccosh(double_complex z);
double_complex ctanh(double_complex z);
double_complex clog(double_complex z);
double_complex casin(double_complex z);
double_complex cacos(double_complex z);
double_complex catan(double_complex z);
double_complex casinh(double_complex z);
double_complex cacosh(double_complex z);
double_complex catanh(double_complex z);
double_complex cproj(double_complex z);
float_complex conjf(float_complex z);
float cabsf(float_complex z);
float cargf(float_complex z);
float_complex csqrtf(float_complex z);
float_complex cexpf(float_complex z);
float_complex cpowf(float_complex a, float_complex b);
float_complex csinf(float_complex z);
float_complex ccosf(float_complex z);
float_complex ctanf(float_complex z);
float_complex csinhf(float_complex z);
float_complex ccoshf(float_complex z);
float_complex ctanhf(float_complex z);
float_complex clogf(float_complex z);
float_complex casinf(float_complex z);
float_complex cacosf(float_complex z);
float_complex catanf(float_complex z);
float_complex casinhf(float_complex z);
float_complex cacoshf(float_complex z);
float_complex catanhf(float_complex z);
float_complex cprojf(float_complex z);
long_double_complex conjl(long_double_complex z);
long double cabsl(long_double_complex z);
long double cargl(long_double_complex z);
long_double_complex csqrtl(long_double_complex z);
long_double_complex cexpl(long_double_complex z);
long_double_complex cpowl(long_double_complex a, long_double_complex b);
long_double_complex csinl(long_double_complex z);
long_double_complex ccosl(long_double_complex z);
long_double_complex ctanl(long_double_complex z);
long_double_complex csinhl(long_double_complex z);
long_double_complex ccoshl(long_double_complex z);
long_double_complex ctanhl(long_double_complex z);
long_double_complex clogl(long_double_complex z);
long_double_complex casinl(long_double_complex z);
long_double_complex cacosl(long_double_complex z);
long_double_complex catanl(long_double_complex z);
long_double_complex casinhl(long_double_complex z);
long_double_complex cacoshl(long_double_complex z);
long_double_complex catanhl(long_double_complex z);
long_double_complex cprojl(long_double_complex z);
#endif

