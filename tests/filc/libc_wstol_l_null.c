extern long wcstol_l(const int *, int **, int, void *);

int main(void)
{
    (void)wcstol_l(0, 0, 10, (void *)1);
    return 0;
}
