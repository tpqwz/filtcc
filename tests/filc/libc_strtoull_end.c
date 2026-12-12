extern void *malloc(unsigned long);
extern unsigned long long strtoull(const char *, char **, int);

int main(void)
{
    char *slot = malloc(4);
    (void)strtoull("12", (char **)slot, 10);
    return 0;
}
