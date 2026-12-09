int asprintf(char **strp, const char *fmt, ...);
int main(void)
{
    char b[4] = {'a', 'b', 'c', 'd'};
    char *p;
    (void)asprintf(&p, "%s", b);
    return 0;
}
