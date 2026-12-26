int utimes(const char *, const void *);

int main(void)
{
    char p[3] = {'a', 'b', 'c'};
    utimes(p, 0);
    return 0;
}
