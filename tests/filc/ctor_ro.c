/* argv strings are read-only before constructors run. A store
 * into argv[0] panics. main does not run. */
extern long write(int, const void *, unsigned long);

__attribute__((constructor)) static void bad(int argc, char **argv,
    char **envp)
{
    (void)argc;
    (void)envp;
    argv[0][0] = 'X';
}

int main(void)
{
    write(1, "no\n", 3);
    return 0;
}
