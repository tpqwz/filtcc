/* Taking the address of an 8-byte parameter registers it on that path.
 * The callee store has to land in the caller's object. */
static long touch(long n)
{
    long *p = &n;
    *p += 3;
    return n;
}

int main(void)
{
    if (touch(4) != 7)
        return 1;
    return 0;
}
