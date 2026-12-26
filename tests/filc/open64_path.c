int open64(const char *, int, unsigned);

int main(void)
{
    char p[3] = {'a', 'b', 'c'};
    open64(p, 0, 0);
    return 0;
}
