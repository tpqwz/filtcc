extern char *strtok_r(char *, const char *, char **);

int main(void)
{
    (void)strtok_r(0, ",", 0);
    return 0;
}
