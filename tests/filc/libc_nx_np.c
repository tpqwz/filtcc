extern int execl(const char *, const char *, ...);

int main(void)
{
    (void)execl(0, "nx", (char *)0);
    return 0;
}
