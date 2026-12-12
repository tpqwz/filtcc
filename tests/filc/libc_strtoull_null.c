extern unsigned long long strtoull(const char *, char **, int);

int main(void)
{
    (void)strtoull(0, 0, 10);
    return 0;
}
