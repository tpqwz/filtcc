extern void *malloc(unsigned long);
extern long write(int, const void *, unsigned long);

int main(void)
{
    char *p = malloc(4);
    p[0] = 'a';
    p[1] = 'b';
    p[2] = 'c';
    p[3] = 'd';
    return (int)write(1, p, 8);
}
