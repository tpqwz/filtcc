void *malloc(unsigned long);
int inet_pton(int, const char *, void *);

/* Sixteen address bytes do not fit in four. */
int main(void)
{
    char *p = malloc(4);

    inet_pton(10, "::1", p);
    return 0;
}
