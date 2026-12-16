extern long double strtold_l(const char *, char **, void *);

int main(void)
{
    (void)strtold_l(0, 0, (void *)1);
    return 0;
}
