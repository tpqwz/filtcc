extern void *malloc(unsigned long);
extern long long strtoll(const char *, char **, int);

int main(void)
{
    char *slot = malloc(4);
    (void)strtoll("12", (char **)slot, 10);
    return 0;
}
