extern int dl_iterate_phdr(int (*)(void *, unsigned long, void *), void *);

int main(void)
{
    (void)dl_iterate_phdr(0, 0);
    return 0;
}
