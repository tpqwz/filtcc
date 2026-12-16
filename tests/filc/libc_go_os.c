void *malloc(unsigned long);
int getopt(int, char **, const char *);

/* An optstring with no NUL is walked one byte at a time. */
int main(void)
{
    char *p = malloc(4);
    char *av[3];

    p[0] = 'a';
    p[1] = 'b';
    p[2] = 'c';
    p[3] = 'd';
    av[0] = "t";
    av[1] = "-z";
    av[2] = 0;
    getopt(2, av, p);
    return 0;
}
