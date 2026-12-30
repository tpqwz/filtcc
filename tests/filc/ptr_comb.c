/* Pointer loads from a local slot and from a heap slot. */
static int x = 11;

int main(void)
{
    int *p = &x;
    int **pp = &p;
    if (*pp != &x || **pp != 11)
        return 1;
    p = 0;
    if (*pp != 0)
        return 2;
    return 0;
}
