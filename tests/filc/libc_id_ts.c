void *malloc(unsigned long);
int timespec_get(void *, int);

/* Base 1 touches 16 bytes. An 8-byte object is short. */
int main(void)
{
    void *p = malloc(8);

    (void)timespec_get(p, 1);
    return 0;
}
