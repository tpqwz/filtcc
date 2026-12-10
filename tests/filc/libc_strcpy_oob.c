extern void *malloc(unsigned long);
extern char *strcpy(char *, const char *);

int main(void)
{
    char *d = malloc(4);
    (void)strcpy(d, "hello");
    return 0;
}
