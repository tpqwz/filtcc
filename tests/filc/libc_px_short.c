int pipe2(int *, int);

/* Four bytes cannot hold two descriptors. */
int main(void)
{
    char slot[4];

    slot[0] = 1;
    slot[1] = 2;
    slot[2] = 3;
    slot[3] = 4;
    (void)pipe2((int *)slot, 0);
    return 0;
}
