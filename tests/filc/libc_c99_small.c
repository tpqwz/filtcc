extern void *malloc(unsigned long);
extern long time(long *);

int main(void)
{
    long *slot = malloc(4);

    (void)time(slot);
    return 0;
}
