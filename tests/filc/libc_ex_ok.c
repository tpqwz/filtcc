#include <errno.h>
#include <fcntl.h>
#include <sys/mman.h>
#include <unistd.h>

int execveat(int, const char *, char *const *, char *const *, int);
int execvpe(const char *, char *const *, char *const *);

/* Failed execs, an anonymous mapping, then echo via the default path. */
int main(void)
{
    char *miss[2];
    char *okav[3];
    char *env[1];
    char *none[2];
    int (*ev)(const char *, char *const *, char *const *);
    void *(*mm)(void *, size_t, int, int, int, off_t);
    unsigned char *p;

    miss[0] = (char *)"x";
    miss[1] = 0;
    okav[0] = (char *)"echo";
    okav[1] = (char *)"ok";
    okav[2] = 0;
    env[0] = 0;
    none[0] = (char *)"no-such-filtcc-cmd";
    none[1] = 0;

    errno = 7;
    ev = execve;
    if (ev("/no/such/filtcc-bin", miss, env) != -1 || errno != 2)
        return 3;
    errno = 7;
    if (execv("/no/such/filtcc-bin", miss) != -1 || errno != 2)
        return 4;
    errno = 7;
    if (execvp("/no/such/filtcc-bin", miss) != -1 || errno != 2)
        return 5;
    errno = 7;
    if (execvpe("/no/such/filtcc-bin", miss, env) != -1 || errno != 2)
        return 6;
    errno = 7;
    if (execveat(AT_FDCWD, "/no/such/filtcc-bin", miss, env, 0) != -1
        || errno != 2)
        return 7;
    errno = 7;
    if (execvpe("no-such-filtcc-cmd", none, env) != -1 || errno != 2)
        return 8;
    errno = 7;
    if (fexecve(-1, miss, env) != -1 || errno != 9)
        return 9;

    errno = 7;
    if (mmap(0, 0, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0)
        != (void *)-1 || errno != 22)
        return 10;

    errno = 7;
    mm = mmap;
    p = mm(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (p == 0 || p == (unsigned char *)-1 || errno != 7)
        return 11;
    p[0] = 0x5a;
    if (p[0] != 0x5a)
        return 12;
    if (mprotect(p, 4096, PROT_READ) != 0)
        return 13;
    if (p[0] != 0x5a)
        return 14;
    if (munmap(p, 4096) != 0)
        return 15;

    execvpe("echo", okav, env);
    return 16;
}
