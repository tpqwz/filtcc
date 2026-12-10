extern void *malloc(unsigned long);
extern char *strtok(char *, const char *);

int main(void)
{
    char *p = malloc(4);
    p[0] = 'a';
    p[1] = 'b';
    p[2] = 'c';
    p[3] = 'd';
    (void)strtok(p, ",");
    return 0;
}
