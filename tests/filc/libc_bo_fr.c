void *memfrob(void *, unsigned long);

int main(void)
{
    char b[1];

    b[0] = 'A';
    (void)memfrob(b, 4);
    return 0;
}
