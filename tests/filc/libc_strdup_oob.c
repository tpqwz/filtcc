extern void *malloc(unsigned long);
extern char *strdup(const char *);

int main(void)
{
    char *s = malloc(4);
    s[0] = 'a';
    s[1] = 'b';
    s[2] = 'c';
    s[3] = 'd';
    (void)strdup(s);
    return 0;
}
