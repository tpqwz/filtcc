extern void *malloc(unsigned long);
extern float strtof(const char *, char **);

int main(void)
{
    char *slot = malloc(4);
    (void)strtof("12", (char **)slot);
    return 0;
}
