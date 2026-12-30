/* An 8-byte parameter often ends at stack offset 0. The range check
 * has to treat that end as inside the parameter, and a lone 8-byte
 * local has the same layout. */
static long addl(long a, long b)
{
    return a + b;
}

static double addd(double a, double b)
{
    return a + b;
}

static long long addll(long long a, long long b)
{
    return a + b;
}

static long double addld(long double a, long double b)
{
    return a + b;
}

int main(void)
{
    long n = 4;
    double d = 1.5;
    int *p;
    int x = 3;

    if (addl(2, 5) != 7)
        return 1;
    if (addd(1.25, 2.5) != 3.75)
        return 2;
    if (addll(3, 4) != 7)
        return 3;
    if (addld(1.0L, 2.0L) != 3.0L)
        return 6;
    if (n != 4 || d != 1.5)
        return 4;
    p = &x;
    if (*p != 3)
        return 5;
    return 0;
}
