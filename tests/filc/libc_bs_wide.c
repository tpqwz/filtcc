unsigned long wcsnlen(const int *, unsigned long);

/* One byte is not a wide character. */
int main(void)
{
    char b[1];

    b[0] = 0;
    wcsnlen((const int *)b, 1);
    return 0;
}
