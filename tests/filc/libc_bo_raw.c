void *rawmemchr(const void *, int);

/* The byte is not in the object, so the scan steps past it. */
int main(void)
{
    char b[4];

    b[0] = 'a';
    b[1] = 'a';
    b[2] = 'a';
    b[3] = 'a';
    (void)rawmemchr(b, 'b');
    return 0;
}
