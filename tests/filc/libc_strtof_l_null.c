extern float strtof_l(const char *, char **, void *);

int main(void)
{
    (void)strtof_l(0, 0, (void *)1);
    return 0;
}
