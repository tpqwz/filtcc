struct in_addr { unsigned s_addr; };
char *inet_ntoa(struct in_addr);

/* The static text is sixteen bytes. The next byte is out of bounds. */
int main(void)
{
    struct in_addr a;
    char *s;
    unsigned char v;

    a.s_addr = 0x04030201u;
    s = inet_ntoa(a);
    v = s[16];
    return v;
}
