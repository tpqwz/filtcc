extern void *malloc(unsigned long);
extern double strtod_l(const char *, char **, void *);

int main(void)
{
    char *slot = malloc(4);

    (void)strtod_l("12", (char **)slot, (void *)1);
    return 0;
}
