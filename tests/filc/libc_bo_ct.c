char *ctermid(char *);
void *malloc(unsigned long);

/* "/dev/tty" is 9 bytes. */
int main(void)
{
    char *p = malloc(1);

    (void)ctermid(p);
    return 0;
}
