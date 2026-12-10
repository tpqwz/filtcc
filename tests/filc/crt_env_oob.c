int main(int argc, char **argv, char **envp)
{
    int n;

    (void)argc;
    (void)argv;
    for (n = 0; envp[n]; n++)
        ;
    {
        char **p = envp + n + 1;
        char *s = *p;
        return s ? 1 : 0;
    }
}
