void *malloc(unsigned long);
int getopt_long(int, char **, const char *, const void *, int *);

struct option {
    const char *name;
    int has_arg;
    int *flag;
    int val;
};

/* A flag slot of one byte cannot hold the int store. */
int main(void)
{
    struct option lo[2];
    char *av[3];
    int *flag = malloc(1);
    int idx = 0;

    lo[0].name = "verbose";
    lo[0].has_arg = 0;
    lo[0].flag = flag;
    lo[0].val = 7;
    lo[1].name = 0;
    lo[1].has_arg = 0;
    lo[1].flag = 0;
    lo[1].val = 0;
    av[0] = "t";
    av[1] = "--verbose";
    av[2] = 0;
    getopt_long(2, av, "", lo, &idx);
    return 0;
}
