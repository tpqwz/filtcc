int mkostemp(char *template, int flags);
int main(void)
{
    (void)mkostemp("/tmp/filc_ro_XXXXXX", 0);
    return 0;
}
