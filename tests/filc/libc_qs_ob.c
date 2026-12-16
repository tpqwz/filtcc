void *malloc(unsigned long);
void qsort_r(void *, unsigned long, unsigned long,
    int (*)(const void *, const void *, void *), void *);

static int cmp(const void *a, const void *b, void *arg)
{
    (void)a;
    (void)b;
    (void)arg;
    return 0;
}

/* Two elements do not fit in four bytes. */
int main(void)
{
    char *p = malloc(4);

    qsort_r(p, 2, 4, cmp, 0);
    return 0;
}
