extern void *malloc(unsigned long);
extern unsigned long strspn(const char *, const char *);

int main(void)
{
    char *acc = malloc(4);
    acc[0] = 'b';
    acc[1] = 'c';
    acc[2] = 'd';
    acc[3] = 'e';
    (void)strspn("a", acc);
    return 0;
}
