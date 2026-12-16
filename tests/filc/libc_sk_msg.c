long sendmsg(int, const void *, int);

/* One byte is not a message header. */
int main(void)
{
    char slot[1];

    slot[0] = 1;
    (void)sendmsg(0, slot, 0);
    return 0;
}
