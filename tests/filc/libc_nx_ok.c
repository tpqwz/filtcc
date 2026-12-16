#include <errno.h>

struct nx_tm {
    int tm_sec;
    int tm_min;
    int tm_hour;
    int tm_mday;
    int tm_mon;
    int tm_year;
    int tm_wday;
    int tm_yday;
    int tm_isdst;
    long tm_gmtoff;
    const char *tm_zone;
};

long mktime(struct nx_tm *);
long timelocal(struct nx_tm *);
void *aligned_alloc(unsigned long, unsigned long);
int posix_memalign(void **, unsigned long, unsigned long);
void free(void *);
int execl(const char *, const char *, ...);
int execlp(const char *, const char *, ...);
int execle(const char *, const char *, ...);
int setenv(const char *, const char *, int);
int strerror_r(int, char *, unsigned long);
void *memset(void *, int, unsigned long);
long write(int, const void *, unsigned long);

static int same(const char *p, const char *s)
{
    int i;

    for (i = 0; s[i]; i++)
        if (p[i] != s[i])
            return 0;
    return p[i] == 0;
}

/* timelocal matches mktime. Allocations are exactly the requested
 * size. A missing program is errno 2. strerror_r leaves errno alone. */
int main(void)
{
    long (*tl)(struct nx_tm *);
    int (*pm)(void **, unsigned long, unsigned long);
    int (*ex)(const char *, const char *, ...);
    int (*sr)(int, char *, unsigned long);
    struct nx_tm a;
    struct nx_tm b;
    char *p;
    void *slot;
    char *env[2];
    char buf[64];
    char tiny[8];
    int i;
    long t;
    long u;

    if (sizeof(struct nx_tm) != 56)
        return 1;
    tl = timelocal;
    pm = posix_memalign;
    ex = execl;
    sr = strerror_r;

    memset(&a, 0, sizeof a);
    a.tm_year = 70;
    a.tm_mday = 32;
    a.tm_isdst = -1;
    memset(&b, 0, sizeof b);
    b.tm_year = 70;
    b.tm_mday = 32;
    b.tm_isdst = -1;
    t = mktime(&a);
    u = tl(&b);
    if (t == -1 || u != t)
        return 2;
    if (a.tm_mon != 1 || a.tm_mday != 1 || a.tm_wday != 0)
        return 3;
    if (b.tm_mon != 1 || b.tm_mday != 1 || b.tm_wday != 0)
        return 4;

    errno = 7;
    p = aligned_alloc(16, 16);
    if (!p || errno != 7 || ((unsigned long)p & 15))
        return 5;
    for (i = 0; i < 16; i++)
        p[i] = (char)i;
    if (p[15] != 15)
        return 6;
    free(p);
    errno = 7;
    if (aligned_alloc(16, 8) || errno != 22)
        return 7;
    errno = 7;
    if (aligned_alloc(3, 3) || errno != 22)
        return 8;
    errno = 7;
    if (aligned_alloc(0, 0) || errno != 22)
        return 9;

    slot = (void *)1;
    errno = 7;
    if (pm(&slot, 64, 24) != 0 || errno != 7)
        return 10;
    if (!slot || ((unsigned long)slot & 63))
        return 11;
    p = slot;
    for (i = 0; i < 24; i++)
        p[i] = 1;
    free(slot);
    slot = (void *)1;
    errno = 7;
    if (posix_memalign(&slot, 4, 16) != 22 || errno != 7
        || slot != (void *)1)
        return 12;
    slot = 0;
    if (posix_memalign(&slot, 16, 0) != 0 || !slot)
        return 13;
    free(slot);

    errno = 7;
    if (ex("/no/such/filtcc-nx", "filtcc-nx", (char *)0) != -1 || errno != 2)
        return 14;
    errno = 7;
    if (execl("/no/such/filtcc-nx", (char *)0) != -1 || errno != 2)
        return 15;
    if (setenv("PATH", "/tmp", 1) != 0)
        return 16;
    errno = 7;
    if (execlp("filtcc-nx-missing", "filtcc-nx-missing", (char *)0) != -1
        || errno != 2)
        return 17;
    errno = 7;
    if (execlp("/no/such/filtcc-nx", "filtcc-nx", "a", (char *)0) != -1
        || errno != 2)
        return 18;
    env[0] = "PATH=/tmp";
    env[1] = 0;
    errno = 7;
    if (execle("/no/such/filtcc-nx", "filtcc-nx", (char *)0, env) != -1
        || errno != 2)
        return 19;

    for (i = 0; i < 64; i++)
        buf[i] = 0x5a;
    errno = 7;
    if (sr(0, buf, 64) != 0 || errno != 7 || !same(buf, "Success")
        || buf[8] != 0x5a)
        return 20;
    for (i = 0; i < 8; i++)
        tiny[i] = 0x5a;
    errno = 7;
    if (strerror_r(2, tiny, 4) != 34 || errno != 7 || tiny[0] != 'N'
        || tiny[1] != 'o' || tiny[2] != ' ' || tiny[3] != 0
        || tiny[4] != 0x5a)
        return 21;
    errno = 7;
    if (strerror_r(2, 0, 0) != 34 || errno != 7)
        return 22;
    for (i = 0; i < 64; i++)
        buf[i] = 0x5a;
    errno = 7;
    if (strerror_r(99999, buf, 64) != 22 || errno != 7
        || !same(buf, "Unknown error 99999"))
        return 23;

    if (write(1, "ok\n", 3) != 3)
        return 24;
    return 0;
}
