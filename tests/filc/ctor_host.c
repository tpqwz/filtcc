/* Hosted -filc still runs each constructor once, from the host
 * startup. A second walk would leave x at 2. */
static int x;

__attribute__((constructor)) static void once(void)
{
    x++;
}

int main(void)
{
    return x == 1 ? 0 : x + 10;
}
