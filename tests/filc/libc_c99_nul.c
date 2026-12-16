extern void *malloc(unsigned long);
extern char *getenv(const char *);

int main(void)
{
    char *p = malloc(4);

    p[0] = 'A';
    p[1] = 'B';
    p[2] = 'C';
    p[3] = 'D';
    (void)getenv(p);
    return 0;
}
