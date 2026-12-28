/* Deep recursion grows the tracked-stack set. Each frame's locals stay
 * usable after its callee returns. */
static int depth(int n)
{
    int a = n;
    int b[4];
    int *pa = &a;
    int *pb = b;
    int r;
    b[0] = n;
    b[3] = n + 1;
    if (n == 0)
        return 0;
    r = depth(n - 1);
    if (*pa != n || pb[0] != n || pb[3] != n + 1)
        return -1000000;
    return r + 1;
}

static int vla_loop(int n)
{
    int i = 0;
    int keep = 5;
    int *pk = &keep;
again:
    {
        int v[n];
        v[0] = i;
        v[n - 1] = i;
        if (v[0] != i || *pk != 5)
            return 1;
        if (++i < 50)
            goto again;
    }
    return *pk == 5 ? 0 : 2;
}

int main(void)
{
    int i;
    for (i = 0; i < 5; i++) {
        if (depth(100) != 100)
            return 2;
        if (vla_loop(8))
            return 3;
    }
    return 0;
}
