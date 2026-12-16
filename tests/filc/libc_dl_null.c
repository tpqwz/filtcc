extern int dladdr(const void *, void *);

int main(void)
{
    int x;

    dladdr(&x, 0);
    return 0;
}
