long write(int, const void *, unsigned long);
void *memcpy(void *, const void *, unsigned long);
void *memmove(void *, const void *, unsigned long);

int main(void)
{
    int x = 7;
    int *src = &x;
    int *dst = 0;
    int *moved = 0;

    memcpy(&dst, &src, sizeof src);
    if (dst != &x || *dst != 7)
        return 2;
    memmove(&moved, &dst, sizeof dst);
    if (moved != &x || *moved != 7)
        return 3;
    if (write(1, "ok", 2) != 2)
        return 4;
    return 0;
}
