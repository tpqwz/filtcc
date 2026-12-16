void *malloc(unsigned long);
int dirfd(void *);

/* The descriptor is a 4-byte load. */
int main(void)
{
    void *p = malloc(1);

    (void)dirfd(p);
    return 0;
}
