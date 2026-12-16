void *opendir(const char *);
int readdir_r(void *, void *, void **);

/* One byte is not a directory entry. */
int main(void)
{
    void *dir;
    char slot[1];
    void *res;

    slot[0] = 1;
    dir = opendir("/");
    res = slot;
    (void)readdir_r(dir, slot, &res);
    return 0;
}
