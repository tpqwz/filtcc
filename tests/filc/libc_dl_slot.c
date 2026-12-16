extern int dlinfo(void *, int, void *);

int main(void)
{
    char b[1];

    (void)dlinfo(0, 1, b);
    return 0;
}
