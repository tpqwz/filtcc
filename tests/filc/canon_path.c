char *canonicalize_file_name(const char *path);
int main(void)
{
    char p[4] = {'/', 't', 'm', 'p'};
    (void)canonicalize_file_name(p);
    return 0;
}
