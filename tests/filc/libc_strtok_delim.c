extern void *malloc(unsigned long);
extern char *strtok(char *, const char *);

int main(void)
{
    char *d = malloc(4);
    char s[2];
    d[0] = 'b';
    d[1] = 'c';
    d[2] = 'd';
    d[3] = 'e';
    s[0] = 'a';
    s[1] = 0;
    (void)strtok(s, d);
    return 0;
}
