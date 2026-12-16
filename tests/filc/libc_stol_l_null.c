extern long strtol_l(const char *, char **, int, void *);

int main(void)
{
    (void)strtol_l(0, 0, 10, (void *)1);
    return 0;
}
