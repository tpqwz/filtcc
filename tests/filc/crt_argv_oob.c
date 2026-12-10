int main(int argc, char **argv)
{
    char **p = argv + argc + 1;
    char *s = *p;
    return s ? 1 : 0;
}
