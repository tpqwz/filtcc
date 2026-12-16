void *malloc(unsigned long);
int timespec_getres(void *, int);

int main(void)
{
    void *p = malloc(8);

    (void)timespec_getres(p, 1);
    return 0;
}
