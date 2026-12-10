extern void *malloc(unsigned long);
extern int open(const char *, int, unsigned);

int main(void)
{
    char *path = malloc(4);
    path[0] = '/';
    path[1] = 't';
    path[2] = 'm';
    path[3] = 'p';
    (void)open(path, 0, 0);
    return 0;
}
