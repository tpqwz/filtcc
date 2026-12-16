extern long wcstol_l(const int *, int **, int, void *);

int main(void)
{
    char b[1];

    b[0] = '1';
    (void)wcstol_l((const int *)b, 0, 10, (void *)1);
    return 0;
}
