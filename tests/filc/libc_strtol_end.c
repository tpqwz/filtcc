extern void *malloc(unsigned long);
extern long strtol(const char *, char **, int);

int main(void)
{
    char *slot = malloc(4);
    (void)strtol("12", (char **)slot, 10);
    return 0;
}
