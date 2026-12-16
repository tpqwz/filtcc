unsigned long strnlen(const char *, unsigned long);

/* Five bytes do not fit in four, and there is no NUL. */
int main(void)
{
    char buf[4];

    buf[0] = 'a';
    buf[1] = 'b';
    buf[2] = 'c';
    buf[3] = 'd';
    (void)strnlen(buf, 5);
    return 0;
}
