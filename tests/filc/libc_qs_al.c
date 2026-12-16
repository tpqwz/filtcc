void *malloc(unsigned long);
int alphasort(const void *, const void *);

/* The name sits 19 bytes into the record. */
int main(void)
{
    void **slot = malloc(8);
    char *tiny = malloc(1);

    *slot = tiny;
    alphasort(slot, slot);
    return 0;
}
