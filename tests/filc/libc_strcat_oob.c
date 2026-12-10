extern void *malloc(unsigned long);
extern char *strcat(char *, const char *);

int main(void)
{
    char *d = malloc(4);
    d[0] = 'a';
    d[1] = 'b';
    d[2] = 0;
    (void)strcat(d, "hello");
    return 0;
}
