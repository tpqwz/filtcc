extern void *malloc(unsigned long);
extern char *strstr(const char *, const char *);

int main(void)
{
    char *p = malloc(4);
    p[0] = 'a';
    p[1] = 'b';
    p[2] = 'c';
    p[3] = 'd';
    (void)strstr(p, "z");
    return 0;
}
