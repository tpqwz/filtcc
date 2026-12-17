void *malloc(unsigned long);
int waitid(int, int, void *, int);

/* A signal record is 128 bytes. Four bytes are short. */
int main(void)
{
    char *p = malloc(4);

    waitid(1, 1, p, 4);
    return 0;
}
