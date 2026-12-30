int main(void)
{
    int *a[1];
    int **p = a;
    a[0] = 0;
    return p[1] != 0;
}
