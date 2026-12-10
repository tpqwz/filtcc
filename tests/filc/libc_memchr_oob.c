extern void *malloc(unsigned long);
extern void *memchr(const void *, int, unsigned long);

int main(void)
{
    char *p = malloc(4);
    p[0] = 'a';
    p[1] = 'b';
    p[2] = 'c';
    p[3] = 'd';
    (void)memchr(p, 'z', 8);
    return 0;
}
