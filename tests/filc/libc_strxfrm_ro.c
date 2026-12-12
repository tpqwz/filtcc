extern unsigned long strxfrm(char *, const char *, unsigned long);

int main(void)
{
    (void)strxfrm((char *)"abcd", "a", 2);
    return 0;
}
