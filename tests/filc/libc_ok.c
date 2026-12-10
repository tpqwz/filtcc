/* The small libc, compiled with -filc. This file defines none of
 * malloc, strlen, memcpy, or write. */
extern void *malloc(unsigned long);
extern void *memcpy(void *, const void *, unsigned long);
extern void free(void *);
extern unsigned long strlen(const char *);
extern long write(int, const void *, unsigned long);

int main(void)
{
    static const char src[] = "hi\n";
    char *p;
    p = malloc(4);
    if (!p || strlen(src) != 3)
        return 2;
    memcpy(p, src, 4);
    if (strlen(p) != 3 || p[0] != 'h' || p[2] != '\n')
        return 3;
    if (write(1, p, 3) != 3)
        return 4;
    free(p);
    return 0;
}
