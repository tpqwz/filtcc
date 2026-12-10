extern void *malloc(unsigned long);
extern char *strtok_r(char *, const char *, char **);

int main(void)
{
    char *save = 0;
    char *p = malloc(4);
    p[0] = 'a';
    p[1] = 'b';
    p[2] = 'c';
    p[3] = 'd';
    (void)strtok_r(p, ",", &save);
    return 0;
}
