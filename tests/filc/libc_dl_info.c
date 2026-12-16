extern int dladdr(const void *, void *);

int main(void)
{
    char buf[8];
    int x;

    dladdr(&x, buf);
    return 0;
}
