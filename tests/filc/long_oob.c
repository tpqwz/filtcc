/* A constant index past a long local must still be checked. */
int main(void)
{
    long a[2];
    a[0] = 1;
    a[1] = 2;
    return (int)a[2];
}
