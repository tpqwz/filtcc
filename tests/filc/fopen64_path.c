void *fopen64(const char *, const char *);

int main(void)
{
    char p[3] = {'a', 'b', 'c'};
    fopen64(p, "r");
    return 0;
}
