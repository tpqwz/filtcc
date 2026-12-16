void explicit_bzero(void *, unsigned long);

/* Four stores into a one-byte object. */
int main(void)
{
    char b[1];

    b[0] = 1;
    explicit_bzero(b, 4);
    return 0;
}
