extern void *dlvsym(void *, const char *, const char *);

int main(void)
{
    char name[4];

    name[0] = 'n';
    name[1] = 'o';
    name[2] = 'p';
    name[3] = 'e';
    (void)dlvsym(0, name, "V");
    return 0;
}
