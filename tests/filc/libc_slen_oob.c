extern void *malloc(unsigned long);
extern unsigned long strlen(const char *);

int main(void)
{
    char *p = malloc(4);
    p[0] = 'a';
    p[1] = 'b';
    p[2] = 'c';
    p[3] = 'd';
    return (int)strlen(p);
}
