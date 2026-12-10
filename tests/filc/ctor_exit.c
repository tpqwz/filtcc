/* exit from main runs destructors. A destructor that calls exit
 * again must not walk the array a second time. */
extern void exit(int);
extern long write(int, const void *, unsigned long);

__attribute__((destructor)) static void again(void)
{
    write(1, "D", 1);
    exit(0);
}

int main(void)
{
    exit(0);
    return 1;
}
