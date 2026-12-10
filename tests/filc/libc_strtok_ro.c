extern char *strtok(char *, const char *);

int main(void)
{
    (void)strtok("a,b", ",");
    return 0;
}
