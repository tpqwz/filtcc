long write(int, const void *, unsigned long);

static int pick(int op)
{
    switch (op) {
    case 1: {
        int n;
        n = 3;
        if (n != 3)
            return 1;
    case 2:
        n = 4;
        return n;
    }
    }
    return 0;
}

int main(void)
{
    if (pick(2) != 4)
        return 2;
    if (pick(1) != 4)
        return 3;
    if (write(1, "ok", 2) != 2)
        return 4;
    return 0;
}
