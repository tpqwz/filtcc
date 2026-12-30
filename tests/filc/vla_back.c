/* A label emitted before a VLA is still a target after the VLA.
 * Cleanup at that label has to run even though the VLA was not
 * declared yet when the label was compiled. */
int main(void)
{
    int x = 1;
    int n = 4;
L:
    if (x == 2)
        return 0;
    {
        int a[n];
        a[0] = 3;
        if (a[0] != 3)
            return 1;
        x = 2;
        goto L;
    }
}
