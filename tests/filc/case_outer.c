/* A case may skip a declaration inside the switch. Locals declared
 * before the switch are already registered and must stay usable. */
static int pick(int op)
{
    int outer = 5;
    switch (op) {
        int inner;
    case 1:
        inner = 7;
        outer += inner;
        break;
    case 2:
        return outer;
    }
    return outer;
}

int main(void)
{
    if (pick(2) != 5)
        return 1;
    if (pick(1) != 12)
        return 2;
    return 0;
}
