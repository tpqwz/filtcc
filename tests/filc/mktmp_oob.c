int mkstemps(char *template, int suffixlen);
int main(void)
{
    char t[4] = {'a', 'b', 'c', 'd'};
    (void)mkstemps(t, 0);
    return 0;
}
