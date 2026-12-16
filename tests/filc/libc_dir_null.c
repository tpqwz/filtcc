void *opendir(const char *);

/* A null path is not a directory. */
int main(void)
{
    (void)opendir(0);
    return 0;
}
