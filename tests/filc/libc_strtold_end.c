extern void *malloc(unsigned long);
extern long double strtold(const char *, char **);

int main(void)
{
    char *slot = malloc(4);
    (void)strtold("12", (char **)slot);
    return 0;
}
