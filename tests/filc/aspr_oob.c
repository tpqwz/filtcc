int asprintf(char **strp, const char *fmt, ...);
int main(void)
{
    char b[1];
    (void)asprintf((char **)b, "hi");
    return 0;
}
