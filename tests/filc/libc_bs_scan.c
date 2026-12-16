char *rindex(const char *, int);

/* A hit does not stop the scan. The missing NUL is still read. */
int main(void)
{
    char b[4];

    b[0] = 'a';
    b[1] = 'b';
    b[2] = 'a';
    b[3] = 'c';
    rindex(b, 'a');
    return 0;
}
