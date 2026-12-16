extern void *aligned_alloc(unsigned long, unsigned long);

/* The object is 16 bytes. The next byte is out of bounds. */
int main(void)
{
    char *p;

    p = aligned_alloc(16, 16);
    p[16] = 1;
    return 0;
}
