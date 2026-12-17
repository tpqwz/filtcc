void *malloc(unsigned long);
int inet_aton(const char *, void *);

/* An address with no NUL is walked one byte at a time. */
int main(void)
{
    char *p = malloc(4);
    unsigned char d[4];

    p[0] = '1';
    p[1] = '.';
    p[2] = '2';
    p[3] = '.';
    inet_aton(p, d);
    return 0;
}
