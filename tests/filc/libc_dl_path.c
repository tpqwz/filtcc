extern void *dlmopen(long, const char *, int);

int main(void)
{
    char p[3];

    p[0] = 'a';
    p[1] = 'b';
    p[2] = 'c';
    (void)dlmopen(0, p, 2);
    return 0;
}
