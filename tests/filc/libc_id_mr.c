void *memrchr(const void *, int, unsigned long);

/* Five bytes requested from a four-byte object. */
int main(void)
{
    char b[4];

    b[0] = 1;
    b[1] = 1;
    b[2] = 1;
    b[3] = 1;
    (void)memrchr(b, 0, 5);
    return 0;
}
