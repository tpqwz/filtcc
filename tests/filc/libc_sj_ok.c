int sigemptyset(void *);
int sigaddset(void *, int);
int sigismember(const void *, int);
int sigprocmask(int, const void *, void *);
int sigsetjmp(void *, int);
int __sigsetjmp(void *, int);
void siglongjmp(void *, int);
long write(int, const void *, unsigned long);

static void zero(void *p, int n)
{
    unsigned char *b = p;
    int i;

    for (i = 0; i < n; i++)
        b[i] = 0;
}

/* A saved mask comes back. A sigsetjmp that did not save leaves it. */
int main(void)
{
    unsigned long env[25];
    unsigned char set[128];
    unsigned char cur[128];
    int (*sj)(void *, int);
    int r;

    sj = __sigsetjmp;
    zero(env, (int)sizeof env);
    zero(set, 128);
    if (sigemptyset(set) != 0 || sigaddset(set, 10) != 0)
        return 1;
    if (sigprocmask(2, set, 0) != 0)
        return 2;
    r = sigsetjmp(env, 1);
    if (r == 0) {
        zero(set, 128);
        if (sigemptyset(set) != 0 || sigaddset(set, 12) != 0)
            return 3;
        if (sigprocmask(2, set, 0) != 0)
            return 4;
        siglongjmp(env, 9);
        return 5;
    }
    if (r != 9)
        return 6;
    zero(cur, 128);
    if (sigprocmask(0, 0, cur) != 0)
        return 7;
    if (sigismember(cur, 10) != 1 || sigismember(cur, 12) != 0)
        return 8;

    zero(env, (int)sizeof env);
    zero(set, 128);
    if (sigemptyset(set) != 0 || sigaddset(set, 10) != 0)
        return 9;
    if (sigprocmask(2, set, 0) != 0)
        return 10;
    r = sj(env, 0);
    if (r == 0) {
        zero(set, 128);
        if (sigemptyset(set) != 0 || sigaddset(set, 12) != 0)
            return 11;
        if (sigprocmask(2, set, 0) != 0)
            return 12;
        siglongjmp(env, 4);
        return 13;
    }
    if (r != 4)
        return 14;
    zero(cur, 128);
    if (sigprocmask(0, 0, cur) != 0)
        return 15;
    if (sigismember(cur, 12) != 1 || sigismember(cur, 10) != 0)
        return 16;
    if (write(1, "ok\n", 3) != 3)
        return 17;
    return 0;
}
