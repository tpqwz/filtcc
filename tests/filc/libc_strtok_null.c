extern char *strtok(char *, const char *);

int main(void)
{
    char s[3];
    s[0] = 'h';
    s[1] = 'i';
    s[2] = 0;
    (void)strtok(s, 0);
    return 0;
}
