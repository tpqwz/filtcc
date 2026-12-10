/* Constructors run before main, in source order. Destructors run
 * from exit after main returns, in reverse source order.
 * stdout is M, then D, then C. */
static char order[4];
static int n;

extern long write(int, const void *, unsigned long);

__attribute__((constructor)) static void ctor_a(void)
{
    order[n++] = 'A';
}

__attribute__((constructor)) static void ctor_b(void)
{
    order[n++] = 'B';
}

__attribute__((destructor)) static void dtor_c(void)
{
    write(1, "C", 1);
}

__attribute__((destructor)) static void dtor_d(void)
{
    write(1, "D", 1);
}

int main(void)
{
    if (n != 2 || order[0] != 'A' || order[1] != 'B')
        return 2;
    if (write(1, "M", 1) != 1)
        return 3;
    return 0;
}
