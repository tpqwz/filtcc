#include <errno.h>
#include <sys/resource.h>
#include <unistd.h>

static void fill(void *p, int n, unsigned char v)
{
    unsigned char *b = p;
    int i;

    for (i = 0; i < n; i++)
        b[i] = v;
}

/* Lower the open-file limit, then read this process's usage. */
int main(void)
{
    struct rlimit no;
    struct rlimit got;
    struct rlimit core;
    struct rlimit core_now;
    struct rusage ru;
    unsigned long preset;

    if (sizeof no != 16 || sizeof ru != 144)
        return 2;
    preset = 0x5a5a5a5a5a5a5a5aul;
    fill(&no, (int)sizeof no, 0x5a);
    errno = 7;
    if (getrlimit(RLIMIT_NOFILE, &no) != 0 || errno != 7)
        return 3;
    if (no.rlim_cur == 0 || no.rlim_cur > no.rlim_max || no.rlim_cur == preset)
        return 4;
    if (no.rlim_max < 128)
        return 5;
    got = no;
    got.rlim_cur = 128;
    errno = 7;
    if (setrlimit(RLIMIT_NOFILE, &got) != 0 || errno != 7)
        return 6;
    fill(&got, (int)sizeof got, 0x5a);
    errno = 7;
    if (getrlimit(RLIMIT_NOFILE, &got) != 0 || errno != 7
        || got.rlim_cur != 128 || got.rlim_max != no.rlim_max)
        return 7;
    errno = 7;
    if (setrlimit(RLIMIT_NOFILE, &no) != 0 || errno != 7)
        return 8;
    fill(&got, (int)sizeof got, 0x5a);
    if (getrlimit(RLIMIT_NOFILE, &got) != 0 || got.rlim_cur != no.rlim_cur
        || got.rlim_max != no.rlim_max)
        return 9;
    got = no;
    got.rlim_cur = no.rlim_max + 1;
    errno = 7;
    if (setrlimit(RLIMIT_NOFILE, &got) != -1 || errno != 22)
        return 10;
    fill(&got, (int)sizeof got, 0);
    if (getrlimit(RLIMIT_NOFILE, &got) != 0 || got.rlim_cur != no.rlim_cur)
        return 11;
    errno = 7;
    if (getrlimit(99, &got) != -1 || errno != 22)
        return 12;
    fill(&core, (int)sizeof core, 0x5a);
    errno = 7;
    if (getrlimit(RLIMIT_CORE, &core) != 0 || errno != 7 || core.rlim_cur == preset)
        return 13;
    core_now = core;
    core_now.rlim_cur = core.rlim_cur == 0 ? 1 : 0;
    errno = 7;
    if (setrlimit(RLIMIT_CORE, &core_now) != 0 || errno != 7)
        return 14;
    fill(&got, (int)sizeof got, 0x5a);
    if (getrlimit(RLIMIT_CORE, &got) != 0 || got.rlim_cur != core_now.rlim_cur
        || got.rlim_max != core.rlim_max)
        return 15;
    if (setrlimit(RLIMIT_CORE, &core) != 0)
        return 16;
    fill(&ru, (int)sizeof ru, 0x5a);
    errno = 7;
    if (getrusage(RUSAGE_SELF, &ru) != 0 || errno != 7)
        return 17;
    if (ru.ru_utime.tv_sec < 0 || ru.ru_utime.tv_usec < 0
        || ru.ru_utime.tv_usec >= 1000000)
        return 18;
    if (ru.ru_stime.tv_sec < 0 || ru.ru_stime.tv_usec < 0
        || ru.ru_stime.tv_usec >= 1000000)
        return 19;
    errno = 7;
    if (getrusage(99, &ru) != -1 || errno != 22)
        return 20;
    if (write(1, "ok\n", 3) != 3)
        return 21;
    return 0;
}
