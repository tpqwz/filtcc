long write(int, const void *, unsigned long);

struct S {
    long a, b, c, d, e;
};

int main(void)
{
    struct S s = {0};
    if (s.a || s.b || s.c || s.d || s.e)
        return 2;
    if (write(1, "ok", 2) != 2)
        return 3;
    return 0;
}
