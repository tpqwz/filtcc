extern void *malloc(unsigned long);
extern int posix_memalign(void **, unsigned long, unsigned long);

int main(void)
{
    void *slot = malloc(4);

    (void)posix_memalign((void **)slot, 16, 16);
    return 0;
}
