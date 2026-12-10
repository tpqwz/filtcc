extern void *malloc(unsigned long);
extern char *strtok_r(char *, const char *, char **);

int main(void)
{
    char *s = malloc(2);
    char *slot = malloc(4);
    s[0] = 'a';
    s[1] = 0;
    (void)strtok_r(s, ",", (char **)slot);
    return 0;
}
