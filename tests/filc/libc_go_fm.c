void *malloc(unsigned long);
void warn(const char *, ...);

/* A format with no NUL is walked one byte at a time. */
int main(void)
{
    char *p = malloc(4);

    p[0] = 'a';
    p[1] = 'b';
    p[2] = 'c';
    p[3] = 'd';
    warn(p);
    return 0;
}
