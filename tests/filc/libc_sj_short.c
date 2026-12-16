int sigsetjmp(void *, int);

/* One word is not a jump buffer. */
int main(void)
{
    unsigned long env[1];

    env[0] = 0;
    (void)sigsetjmp(env, 0);
    return 0;
}
