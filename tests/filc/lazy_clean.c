/* Cleanup takes the scalar's address without a unary &. */
static int seen;

static void note(int *p)
{
    seen = *p;
    *p = 0;
}

static int run(void)
{
    int x __attribute__((cleanup(note))) = 9;
    if (x != 9)
        return 1;
    return 0;
}

int main(void)
{
    if (run() != 0)
        return 1;
    if (seen != 9)
        return 2;
    return 0;
}
