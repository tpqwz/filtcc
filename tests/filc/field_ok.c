struct S {
    int n;
    int a[2];
};

static int g = 4;
static int ga[3] = {1, 2, 3};

int main(void)
{
    struct S s;
    int i;
    s.n = 5;
    s.a[0] = 6;
    s.a[1] = 7;
    if (s.n != 5 || s.a[0] != 6 || s.a[1] != 7)
        return 1;
    if (g != 4 || ga[2] != 3)
        return 2;
    i = 1;
    if (s.a[i] != 7)
        return 3;
    return 0;
}
