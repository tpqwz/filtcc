extern void *malloc(unsigned long);
extern long double strtold_l(const char *, char **, void *);

int main(void)
{
    char *slot = malloc(4);

    (void)strtold_l("12", (char **)slot, (void *)1);
    return 0;
}
