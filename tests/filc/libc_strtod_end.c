extern void *malloc(unsigned long);
extern double strtod(const char *, char **);

int main(void)
{
    char *slot = malloc(4);
    (void)strtod("12", (char **)slot);
    return 0;
}
