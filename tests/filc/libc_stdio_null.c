extern void *fopen(const char *, const char *);

int main(void)
{
    (void)fopen(0, "r");
    return 0;
}
