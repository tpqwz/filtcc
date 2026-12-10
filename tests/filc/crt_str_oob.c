int main(int argc, char **argv)
{
    int i;

    (void)argc;
    i = 0;
    while (argv[0][i])
        i++;
    return argv[0][i + 1];
}
