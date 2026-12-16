void *reallocarray(void *, unsigned long, unsigned long);

int main(void)
{
    char *p = reallocarray(0, 2, 8);

    p[16] = 1;
    return 0;
}
