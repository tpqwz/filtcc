extern void *malloc(unsigned long);
extern int strerror_r(int, char *, unsigned long);

int main(void)
{
    char *p = malloc(4);

    (void)strerror_r(2, p, 8);
    return 0;
}
