int strverscmp(const char *, const char *);

/* The four bytes match, so the next load is past the object. */
int main(void)
{
    char b[4];

    b[0] = 'a';
    b[1] = 'b';
    b[2] = 'c';
    b[3] = 'd';
    (void)strverscmp(b, "abcdX");
    return 0;
}
