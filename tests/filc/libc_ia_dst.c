void *malloc(unsigned long);
int inet_aton(const char *, void *);

/* Four address bytes do not fit in one. */
int main(void)
{
    char *p = malloc(1);

    inet_aton("1.2.3.4", p);
    return 0;
}
