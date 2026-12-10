/* One pointer past argv's NULL is out of bounds. The load is a
 * pointer, so the check is 8 bytes. main does not run. */
extern long write(int, const void *, unsigned long);

__attribute__((constructor)) static void bad(int argc, char **argv,
    char **envp)
{
    char **p;
    char *s;
    (void)envp;
    p = argv + argc + 1;
    s = *p;
    (void)s;
}

int main(void)
{
    write(1, "no\n", 3);
    return 0;
}
