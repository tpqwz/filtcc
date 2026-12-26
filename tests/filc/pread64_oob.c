long pread64(int, void *, unsigned long, long);

int main(void)
{
    char buf[4];
    (void)pread64(-1, buf, 8, 0);
    return 0;
}
