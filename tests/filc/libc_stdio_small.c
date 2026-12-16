extern void *malloc(unsigned long);
extern int sscanf(const char *, const char *, ...);

int main(void)
{
    char *slot = malloc(4);

    (void)sscanf("1", "%p", slot);
    return 0;
}
