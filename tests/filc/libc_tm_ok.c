#include <errno.h>
#include <sys/time.h>
#include <sys/times.h>
#include <time.h>
#include <unistd.h>

char *strptime(const char *, const char *, struct tm *);
char *strptime_l(const char *, const char *, struct tm *, void *);
unsigned long wcsftime_l(int *, unsigned long, const int *, const struct tm *,
    void *);

static const int wfmt[] = {'%', 'Y', '-', '%', 'm', '-', '%', 'd', 0};

static int same(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

static int waited(const struct timespec *a, const struct timespec *b, long need)
{
    long sec = (long)b->tv_sec - (long)a->tv_sec;
    long nsec = b->tv_nsec - a->tv_nsec;

    if (nsec < 0) {
        nsec += 1000000000L;
        sec--;
    }
    if (sec > 0)
        return 1;
    if (sec < 0)
        return 0;
    return nsec >= need;
}

/* Clocks, sleeps, and broken-down civil time. */
int main(void)
{
    struct timespec ts, res, req, a, b;
    struct timeval tv;
    struct tms cpu;
    struct tm tm, out;
    time_t t;
    clock_t ticks, again;
    char text[32];
    char *end;
    int wide[16];
    int i;
    int (*cg)(clockid_t, struct timespec *);
    int (*ns)(const struct timespec *, struct timespec *);
    struct tm *(*gr)(const time_t *, struct tm *);
    const char *asc = "Thu Jan  1 00:16:40 1970\n";
    const char *ct = "Wed Dec 31 19:00:00 1969\n";

    ts.tv_sec = 0;
    ts.tv_nsec = -1;
    cg = clock_gettime;
    if (cg(CLOCK_REALTIME, &ts) != 0)
        return 5;
    if (ts.tv_sec < 1600000000 || ts.tv_nsec < 0 || ts.tv_nsec > 999999999)
        return 6;
    ts.tv_sec = 0;
    ts.tv_nsec = -1;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0 || ts.tv_sec < 0
        || ts.tv_nsec < 0 || ts.tv_nsec > 999999999)
        return 7;
    errno = 7;
    if (clock_gettime(99, &ts) != -1 || errno != 22)
        return 8;

    res.tv_sec = 9;
    res.tv_nsec = 9;
    if (clock_getres(CLOCK_REALTIME, &res) != 0 || res.tv_sec != 0
        || res.tv_nsec != 1)
        return 9;
    errno = 7;
    if (clock_getres(CLOCK_REALTIME, 0) != 0 || errno != 7)
        return 10;
    errno = 7;
    if (clock_getres(99, &res) != -1 || errno != 22)
        return 11;

    tv.tv_sec = 0;
    tv.tv_usec = -1;
    if (gettimeofday(&tv, 0) != 0 || tv.tv_sec < 1600000000
        || tv.tv_usec < 0 || tv.tv_usec > 999999)
        return 12;
    errno = 7;
    if (gettimeofday(0, 0) != 0 || errno != 7)
        return 13;

    if (clock_gettime(CLOCK_MONOTONIC, &a) != 0)
        return 14;
    req.tv_sec = 0;
    req.tv_nsec = 20000000;
    ns = nanosleep;
    if (ns(&req, 0) != 0)
        return 15;
    if (clock_gettime(CLOCK_MONOTONIC, &b) != 0 || !waited(&a, &b, 10000000))
        return 16;
    req.tv_nsec = 1000000000;
    errno = 7;
    if (nanosleep(&req, 0) != -1 || errno != 22)
        return 17;

    if (clock_gettime(CLOCK_MONOTONIC, &a) != 0)
        return 18;
    req.tv_sec = 0;
    req.tv_nsec = 15000000;
    if (clock_nanosleep(CLOCK_MONOTONIC, 0, &req, 0) != 0)
        return 19;
    if (clock_gettime(CLOCK_MONOTONIC, &b) != 0 || !waited(&a, &b, 10000000))
        return 20;
    req.tv_nsec = 1000000000;
    errno = 7;
    if (clock_nanosleep(CLOCK_MONOTONIC, 0, &req, 0) != 22 || errno != 7)
        return 21;
    errno = 7;
    if (clock_nanosleep(99, 0, &req, 0) != 22 || errno != 7)
        return 22;
    if (clock_gettime(CLOCK_MONOTONIC, &a) != 0)
        return 23;
    b = a;
    b.tv_nsec += 15000000;
    if (b.tv_nsec >= 1000000000) {
        b.tv_nsec -= 1000000000;
        b.tv_sec++;
    }
    if (clock_nanosleep(CLOCK_MONOTONIC, TIMER_ABSTIME, &b, 0) != 0)
        return 24;
    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0 || !waited(&a, &ts, 10000000))
        return 25;

    t = 0;
    gr = gmtime_r;
    if (gr(&t, &out) != &out)
        return 26;
    if (out.tm_year != 70 || out.tm_mon != 0 || out.tm_mday != 1)
        return 27;
    if (out.tm_hour != 0 || out.tm_min != 0 || out.tm_sec != 0)
        return 28;
    if (out.tm_wday != 4 || out.tm_yday != 0 || out.tm_isdst != 0
        || out.tm_gmtoff != 0 || !same(out.tm_zone, "GMT"))
        return 29;

    if (localtime_r(&t, &out) != &out)
        return 30;
    if (out.tm_year != 69 || out.tm_mon != 11 || out.tm_mday != 31)
        return 31;
    if (out.tm_hour != 19 || out.tm_min != 0 || out.tm_sec != 0 || out.tm_wday != 3)
        return 32;
    if (out.tm_isdst != 0 || out.tm_gmtoff != -18000 || !same(out.tm_zone, "EST"))
        return 33;

    tm.tm_year = 70;
    tm.tm_mon = 0;
    tm.tm_mday = 1;
    tm.tm_hour = 0;
    tm.tm_min = 16;
    tm.tm_sec = 40;
    tm.tm_isdst = 5;
    t = timegm(&tm);
    if (t != 1000 || tm.tm_wday != 4 || tm.tm_yday != 0 || tm.tm_isdst != 0
        || tm.tm_gmtoff != 0 || !same(tm.tm_zone, "GMT"))
        return 34;
    if (gmtime_r(&t, &out) != &out || out.tm_min != 16 || out.tm_sec != 40)
        return 35;

    if (asctime_r(&out, text) != text || !same(text, asc))
        return 36;
    t = 0;
    if (ctime_r(&t, text) != text || !same(text, ct))
        return 37;

    text[0] = 0;
    if (strftime_l(text, sizeof text, "%Y-%m-%d", &out, 0) != 10
        || !same(text, "1970-01-01"))
        return 38;
    for (i = 0; i < 16; i++)
        wide[i] = 9;
    if (wcsftime_l(wide, 16, wfmt, &out, 0) != 10)
        return 39;
    if (wide[0] != '1' || wide[1] != '9' || wide[2] != '7' || wide[3] != '0'
        || wide[4] != '-' || wide[5] != '0' || wide[6] != '1' || wide[10] != 0)
        return 40;

    tm.tm_year = 0;
    tm.tm_mon = 0;
    tm.tm_mday = 0;
    end = strptime("1970-01-01X", "%Y-%m-%d", &tm);
    if (!end || *end != 'X' || tm.tm_year != 70 || tm.tm_mon != 0 || tm.tm_mday != 1)
        return 41;
    if (strptime("1970/01/01", "%Y-%m-%d", &tm) != 0)
        return 42;
    end = strptime_l("1970-01-01", "%Y-%m-%d", &tm, 0);
    if (!end || *end != 0)
        return 43;

    ticks = times(&cpu);
    again = times(0);
    if (ticks <= 0 || again < ticks)
        return 44;

    if (write(1, "ok\n", 3) != 3)
        return 45;
    return 0;
}
