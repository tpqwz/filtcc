extern int dladdr1(const void *, void *, void **, int);

int main(void)
{
    char info[32];
    char tiny[4];
    int x;

    dladdr1(&x, info, (void **)tiny, 1);
    return 0;
}
