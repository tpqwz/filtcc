extern void *dlsym(void *, const char *);

int main(void)
{
    dlsym((void *)8, "filc_dl_answer");
    return 0;
}
