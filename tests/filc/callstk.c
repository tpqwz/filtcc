/* SysV stack arguments loaded from locals must survive -filc checks.
 * Those checks are calls, and they fault if gfunc_call has already
 * pushed and left rsp only 8-byte aligned. */
static int sum7(int a, int b, int c, int d, int e, int f, int g)
{
    return a + b + c + d + e + f + g;
}

static int sum8(int a, int b, int c, int d, int e, int f, int g, int h)
{
    return g + h;
}

static double ninth(double a, double b, double c, double d,
                    double e, double f, double g, double h, double i)
{
    return i;
}

static long double seventh_ld(int a, int b, int c, int d, int e, int f,
                              long double x)
{
    return x;
}

struct pair {
    int *p;
    int n;
};

static int seventh_struct(int a, int b, int c, int d, int e, int f,
                          struct pair s)
{
    return *s.p + s.n;
}

int main(void)
{
    int x = 7;
    int y = 8;
    double z = 4.25;
    long double w = 3.5L;
    struct pair s;

    s.p = &x;
    s.n = 3;

    if (sum7(1, 2, 3, 4, 5, 6, x) != 28)
        return 1;
    if (sum8(1, 2, 3, 4, 5, 6, x, y) != 15)
        return 2;
    if (ninth(1, 2, 3, 4, 5, 6, 7, 8, z) != 4.25)
        return 3;
    if (seventh_ld(1, 2, 3, 4, 5, 6, w) != 3.5L)
        return 4;
    if (seventh_struct(1, 2, 3, 4, 5, 6, s) != 10)
        return 5;
    return 0;
}
