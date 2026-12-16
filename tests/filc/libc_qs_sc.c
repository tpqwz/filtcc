int scandirat(int, const char *, void *, void *, void *);

int main(void)
{
    void *list;

    scandirat(-100, 0, &list, 0, 0);
    return 0;
}
