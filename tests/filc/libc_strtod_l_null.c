extern double strtod_l(const char *, char **, void *);

int main(void)
{
    (void)strtod_l(0, 0, (void *)1);
    return 0;
}
