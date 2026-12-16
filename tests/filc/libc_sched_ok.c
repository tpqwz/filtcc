#include <errno.h>
#include <sched.h>
#include <unistd.h>

int sched_getaffinity(int pid, unsigned long len, void *mask);
int sched_setaffinity(int pid, unsigned long len, const void *mask);

static void fill(void *p, int n, unsigned char v)
{
    unsigned char *b = p;
    int i;

    for (i = 0; i < n; i++)
        b[i] = v;
}

/* Read the CPU mask, reject an empty one, and read the time slice. */
int main(void)
{
    cpu_set_t set;
    cpu_set_t again;
    cpu_set_t empty;
    struct sched_param sp;
    struct timespec ts;
    unsigned char saved[8];
    unsigned char *b;
    int i, any;

    if (sizeof set != 128 || sizeof sp != 4 || sizeof ts != 16)
        return 2;
    fill(&set, (int)sizeof set, 0x5a);
    errno = 7;
    if (sched_getaffinity(0, sizeof set, &set) != 0 || errno != 7)
        return 3;
    b = (unsigned char *)&set;
    any = 0;
    for (i = 0; i < 8; i++)
        any |= b[i];
    if (!any || b[8] != 0)
        return 4;
    for (i = 0; i < 8; i++)
        saved[i] = b[i];
    errno = 7;
    if (sched_setaffinity(0, sizeof set, &set) != 0 || errno != 7)
        return 5;
    fill(&again, (int)sizeof again, 0);
    if (sched_getaffinity(0, sizeof again, &again) != 0)
        return 6;
    b = (unsigned char *)&again;
    for (i = 0; i < 8; i++) {
        if (b[i] != saved[i])
            return 7;
    }
    fill(&empty, (int)sizeof empty, 0);
    errno = 7;
    if (sched_setaffinity(0, sizeof empty, &empty) != -1 || errno != 22)
        return 8;
    fill(&again, (int)sizeof again, 0);
    if (sched_getaffinity(0, sizeof again, &again) != 0)
        return 9;
    b = (unsigned char *)&again;
    for (i = 0; i < 8; i++) {
        if (b[i] != saved[i])
            return 10;
    }
    errno = 7;
    if (sched_getaffinity(0, 4, &set) != -1 || errno != 22)
        return 11;
    errno = 7;
    if (sched_getaffinity(0, 0, 0) != -1 || errno != 22)
        return 12;
    errno = 7;
    if (sched_getaffinity(99, sizeof set, &set) != -1 || errno != 3)
        return 13;
    fill(&sp, (int)sizeof sp, 0x5a);
    errno = 7;
    if (sched_getparam(0, &sp) != 0 || errno != 7 || sp.sched_priority != 0)
        return 14;
    errno = 7;
    if (sched_setparam(0, &sp) != 0 || errno != 7)
        return 15;
    sp.sched_priority = 1;
    errno = 7;
    if (sched_setparam(0, &sp) != -1 || errno != 22)
        return 16;
    if (sched_getparam(0, &sp) != 0 || sp.sched_priority != 0)
        return 17;
    errno = 7;
    if (sched_getparam(99, &sp) != -1 || errno != 3)
        return 18;
    fill(&ts, (int)sizeof ts, 0x5a);
    errno = 7;
    if (sched_rr_get_interval(0, &ts) != 0 || errno != 7)
        return 19;
    if (ts.tv_sec != 0 || ts.tv_nsec <= 0)
        return 20;
    errno = 7;
    if (sched_rr_get_interval(99, &ts) != -1 || errno != 3)
        return 21;
    if (write(1, "ok\n", 3) != 3)
        return 22;
    return 0;
}
