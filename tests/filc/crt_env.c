int main(int argc, char **argv, char **envp)
{
    int n;

    (void)argc;
    (void)argv;
    if (!envp)
        return 2;
    for (n = 0; envp[n]; n++) {
        int i = 0;
        while (envp[n][i])
            i++;
        if (envp[n][i] != 0)
            return 3;
    }
    return 0;
}
