void __assert_fail(const char *, const char *, unsigned, const char *);

int main(void)
{
    __assert_fail("0", "assert_fail.c", 1, "main");
    return 0;
}
