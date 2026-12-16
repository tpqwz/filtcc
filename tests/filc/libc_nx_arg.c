extern int execl(const char *, const char *, ...);

int main(void)
{
    char arg[4];

    arg[0] = 'a';
    arg[1] = 'b';
    arg[2] = 'c';
    arg[3] = 'd';
    (void)execl("/no/such/filtcc-nx", arg, (char *)0);
    return 0;
}
