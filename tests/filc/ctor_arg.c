/* A constructor may take argc, argv, and envp. The startup passes
 * a capability for each pointer, and each string is read-only. */
static int saw;

__attribute__((constructor)) static void take(int argc, char **argv,
    char **envp)
{
    int i;
    if (argc < 1 || !argv || !argv[0] || !argv[0][0])
        return;
    i = 0;
    while (envp[i])
        i++;
    if (envp[i])
        return;
    saw = 1;
}

int main(void)
{
    return saw == 1 ? 0 : 2;
}
