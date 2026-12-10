extern void *malloc(unsigned long);
extern int strcmp(const char *, const char *);

int main(void)
{
    char *p = malloc(4);
    p[0] = 'h';
    p[1] = 'i';
    p[2] = 'h';
    p[3] = 'i';
    (void)strcmp(p, "hihi");
    return 0;
}
