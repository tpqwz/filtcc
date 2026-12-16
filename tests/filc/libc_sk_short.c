int socketpair(int, int, int, int *);

/* Four bytes cannot hold two descriptors. */
int main(void)
{
    char slot[4];

    slot[0] = 1;
    slot[1] = 2;
    slot[2] = 3;
    slot[3] = 4;
    (void)socketpair(1, 1, 0, (int *)slot);
    return 0;
}
