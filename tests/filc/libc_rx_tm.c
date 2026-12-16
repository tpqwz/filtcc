int unsetenv(const char *);
char *tempnam(const char *, const char *);

int main(void)
{
    char b[4];

    b[0] = 'a';
    b[1] = 'b';
    b[2] = 'c';
    b[3] = 'd';
    (void)unsetenv("TMPDIR");
    (void)tempnam(b, 0);
    return 0;
}
