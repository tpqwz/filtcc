void *malloc(unsigned long);
int rand_r(unsigned *);

/* The seed is a 4-byte word. */
int main(void)
{
    unsigned *p = malloc(1);

    (void)rand_r(p);
    return 0;
}
