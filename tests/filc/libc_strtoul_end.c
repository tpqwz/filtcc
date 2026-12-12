extern void *malloc(unsigned long);
extern unsigned long strtoul(const char *, char **, int);

int main(void)
{
    char *slot = malloc(4);
    (void)strtoul("12", (char **)slot, 10);
    return 0;
}
