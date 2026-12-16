extern int execl(const char *, const char *, ...);

int main(void)
{
    char path[4];

    path[0] = 'a';
    path[1] = 'b';
    path[2] = 'c';
    path[3] = 'd';
    (void)execl(path, "nx", (char *)0);
    return 0;
}
