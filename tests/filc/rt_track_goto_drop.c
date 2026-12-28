/* A VLA dropped by a backward goto is no longer reachable. */
int main(void)
{
    int n = 16;
    int i = 0;
    int *stale = 0;
again:
    if (stale) {
        *stale = 1;
        return 0;
    }
    {
        int v[n];
        v[0] = i;
        stale = &v[n - 1];
        i++;
        goto again;
    }
    return 0;
}
