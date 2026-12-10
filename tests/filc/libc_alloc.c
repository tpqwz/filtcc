extern void *calloc(unsigned long, unsigned long);
extern void *realloc(void *, unsigned long);
extern void *memset(void *, int, unsigned long);
extern int memcmp(const void *, const void *, unsigned long);
extern void free(void *);

int main(void)
{
    unsigned char *p = calloc(4, 1);
    unsigned char q[4];
    if (!p || p[0] || p[3])
        return 2;
    p[0] = 'h';
    p = realloc(p, 8);
    if (!p || p[0] != 'h')
        return 3;
    memset(p + 1, 'z', 3);
    q[0] = 'h';
    q[1] = 'z';
    q[2] = 'z';
    q[3] = 'z';
    if (memcmp(p, q, 4) != 0)
        return 4;
    p[7] = 'q';
    free(p);
    return 0;
}
