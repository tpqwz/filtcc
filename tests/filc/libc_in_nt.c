void *malloc(unsigned long);
const char *inet_ntop(int, const void *, char *, unsigned);

/* The printed address does not fit in four bytes. */
int main(void)
{
    unsigned char src[4];
    char *d = malloc(4);

    src[0] = 255;
    src[1] = 255;
    src[2] = 255;
    src[3] = 255;
    inet_ntop(2, src, d, 16);
    return 0;
}
