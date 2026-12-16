extern void *malloc(unsigned long);
extern long strtol_l(const char *, char **, int, void *);

int main(void)
{
    char *slot = malloc(4);

    (void)strtol_l("12", (char **)slot, 10, (void *)1);
    return 0;
}
