/* GNU conditional addresses. Taking the address of either arm has to
 * register a scalar that was not registered at its declaration. */
int main(void)
{
    int a = 1;
    int b = 2;
    int c = 1;
    *(c ? &a : &b) = 8;
    if (a != 8 || b != 2)
        return 1;
    c = 0;
    *(c ? &a : &b) = 9;
    if (a != 8 || b != 9)
        return 2;
    return 0;
}
