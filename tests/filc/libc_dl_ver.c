extern void *dlvsym(void *, const char *, const char *);

int main(void)
{
    char ver[4];

    ver[0] = 'G';
    ver[1] = 'L';
    ver[2] = 'I';
    ver[3] = 'B';
    (void)dlvsym(0, "filc_dl_answer", ver);
    return 0;
}
