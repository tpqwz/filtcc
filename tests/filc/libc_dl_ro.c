extern int dladdr(const void *, void *);

static const char info[32] = {1};

int main(void)
{
    int x;

    dladdr(&x, (void *)info);
    return 0;
}
