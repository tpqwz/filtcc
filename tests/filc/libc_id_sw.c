void swab(const void *, void *, long);

/* The second destination byte is past a 1-byte object. */
int main(void)
{
    char s[2];
    char d[1];

    s[0] = 'a';
    s[1] = 'b';
    d[0] = 0;
    swab(s, d, 2);
    return 0;
}
