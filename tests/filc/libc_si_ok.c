#include <errno.h>
#include <sys/sysinfo.h>
#include <unistd.h>

static void fill(unsigned char *p, int n)
{
    int i;

    for (i = 0; i < n; i++)
        p[i] = 0x5a;
}

static int untouched(const unsigned char *p, int n)
{
    int i;

    for (i = 0; i < n; i++)
        if (p[i] != 0x5a)
            return 0;
    return 1;
}

/* The kernel writes a 112-byte record. Bytes past that stay put. */
int main(void)
{
    unsigned char raw[160];
    unsigned char raw2[160];
    struct sysinfo *a;
    struct sysinfo *b;
    int (*fn)(struct sysinfo *);
    int i;

    if (sizeof(struct sysinfo) != 112)
        return 2;
    a = (struct sysinfo *)raw;
    fill(raw, 160);
    errno = 7;
    if (sysinfo(a) != 0 || errno != 7)
        return 3;
    if (untouched(raw, 112))
        return 4;
    if (a->uptime <= 0 || a->totalram == 0 || a->freeram > a->totalram)
        return 5;
    if (a->procs == 0 || a->mem_unit == 0)
        return 6;
    for (i = 112; i < 160; i++)
        if (raw[i] != 0x5a)
            return 7;
    b = (struct sysinfo *)raw2;
    fill(raw2, 160);
    fn = sysinfo;
    errno = 7;
    if (fn(b) != 0 || errno != 7)
        return 8;
    if (b->uptime <= 0 || b->totalram == 0 || b->freeram > b->totalram)
        return 9;
    if (b->procs == 0 || b->mem_unit == 0)
        return 10;
    if (raw2[112] != 0x5a)
        return 11;
    if (write(1, "ok\n", 3) != 3)
        return 12;
    return 0;
}
