/* The scalar is used before its address is taken. Registration has
 * to happen at the address, and the later store has to be visible. */
static void bump(int *p)
{
    *p += 4;
}

int main(void)
{
    int x = 3;
    int y = x + 1;
    if (y != 4)
        return 1;
    bump(&x);
    if (x != 7)
        return 2;
    return 0;
}
