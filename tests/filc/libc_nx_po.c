extern int posix_memalign(void **, unsigned long, unsigned long);

/* Size 24 is not rounded up to the alignment. */
int main(void)
{
    char *p = 0;

    if (posix_memalign((void **)&p, 64, 24) != 0)
        return 2;
    p[24] = 1;
    return 0;
}
