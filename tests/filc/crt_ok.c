/* -filc -nostdlib program whose entry is main. The startup file
 * calls it. argv[0] and the terminating NULL are in bounds. */
extern long write(int, const void *, unsigned long);

int main(int argc, char **argv)
{
    static const char msg[] = "hi\n";
    int i;

    if (argc < 1 || !argv[0] || !argv[0][0] || argv[argc])
        return 2;
    i = 0;
    while (argv[0][i])
        i++;
    if (argv[0][i] != 0)
        return 3;
    if (write(1, msg, 3) != 3)
        return 4;
    return 0;
}
