extern unsigned long strtoul(const char *, char **, int);

int main(void)
{
    (void)strtoul(0, 0, 10);
    return 0;
}
