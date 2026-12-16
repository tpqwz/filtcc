#include <ctype.h>
#include <errno.h>
#include <inttypes.h>
#include <setjmp.h>
#include <signal.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <wchar.h>
#include <wctype.h>

static int ready;

static void done(void)
{
    if (ready)
        (void)write(1, "ok\n", 3);
}

static int icmp(const void *a, const void *b)
{
    return *(const int *)a - *(const int *)b;
}

static void hop(jmp_buf jb)
{
    longjmp(jb, 0);
}

int main(void)
{
    div_t dv;
    imaxdiv_t id;
    int seq[5];
    int key;
    int *found;
    char *end;
    char *env;
    char buf[80];
    char tiny[4];
    char mb[8];
    wchar_t wide[16];
    wchar_t *wend;
    wchar_t wsmall[8];
    mbstate_t st;
    struct tm when;
    struct tm *gt;
    struct tm *lt;
    time_t now;
    time_t zero;
    time_t got;
    jmp_buf jb;
    volatile int hopped;
    void (*prev)(int);
    long long lmin;
    intmax_t iv;
    uintmax_t uv;
    wctype_t desc;
    size_t n;
    int i;

    if (atexit(0) != -1)
        return 2;
    if (atexit(done) != 0)
        return 3;

    errno = 7;
    if (abs(0) != 0 || abs(-1) != 1 || abs((-2147483647) - 1) != (-2147483647) - 1
        || errno != 7)
        return 4;
    lmin = (-9223372036854775807LL) - 1LL;
    if (labs(lmin) != lmin || llabs(lmin) != lmin || imaxabs(-5) != 5 || errno != 7)
        return 5;
    dv = div(-5, 2);
    if (dv.quot != -2 || dv.rem != -1)
        return 6;
    dv = div(5, -2);
    if (dv.quot != -2 || dv.rem != 1)
        return 7;
    id = imaxdiv(-5, 2);
    if (id.quot != -2 || id.rem != -1 || errno != 7)
        return 8;

    errno = 7;
    srand(1);
    if (rand() != 1804289383 || rand() != 846930886 || rand() != 1681692777
        || errno != 7)
        return 9;

    errno = 7;
    if (isspace(' ') != 8192 || isblank('\t') != 1 || isdigit('9') != 2048
        || isalpha('A') != 1024 || isxdigit('f') != 4096 || errno != 7)
        return 10;
    if (tolower('A') != 'a' || tolower(-1) != -1 || toupper('z') != 'Z')
        return 11;
    if (iswdigit(L'9') != 1 || iswblank(L'\t') != 1 || iswalpha(L'A') != 1024
        || iswalpha(0xE9) != 0 || iswxdigit(L'f') != 4096 || iswspace(L' ') != 8192
        || iswupper(L'A') != 256 || iswalnum(L'A') != 8 || iswcntrl(L'\n') != 2
        || iswgraph(L'!') != 32768 || iswlower(L'a') != 512 || iswprint(L' ') != 16384
        || iswpunct(L'.') != 4)
        return 12;
    desc = wctype("digit");
    if (!desc || wctype("nope") != 0 || !iswctype(L'7', desc))
        return 13;
    if (towlower(L'A') != 97 || towupper(L'Z') != 90
        || towctrans(L'A', wctrans("tolower")) != 97)
        return 14;

    errno = 7;
    end = 0;
    iv = strtoimax("  -42abc", &end, 10);
    if (iv != -42 || !end || *end != 'a' || end[-1] != '2' || errno != 7)
        return 15;
    errno = 7;
    uv = strtoumax("42xyz", &end, 10);
    if (uv != 42 || *end != 'x' || errno != 7)
        return 16;

    errno = 7;
    wend = 0;
    if (wcstol(L"  42abc", &wend, 10) != 42 || !wend || *wend != L'a' || wend[-1] != L'2'
        || errno != 7)
        return 17;
    errno = 7;
    wend = 0;
    if (wcstod(L"3.5xyz", &wend) != 3.5 || !wend || *wend != L'x' || errno != 7)
        return 18;
    if (wcslen(L"Ab") != 2 || wcscmp(L"ab", L"ac") >= 0 || wcscmp(L"ab", L"ab") != 0)
        return 19;

    errno = 7;
    if (mblen(0, 0) != 0 || errno != 7)
        return 20;
    if (mblen("a", 1) != 1 || mblen("", 1) != 0 || errno != 7)
        return 21;
    errno = 7;
    if (mblen("\x80", 1) != -1 || errno != 84)
        return 22;
    errno = 7;
    wide[0] = 0;
    if (mbtowc(wide, "Z", 1) != 1 || wide[0] != 90 || errno != 7)
        return 23;
    if (mbtowc(0, 0, 0) != 0)
        return 24;
    errno = 7;
    mb[0] = 0;
    if (wctomb(mb, L'Q') != 1 || mb[0] != 'Q' || errno != 7)
        return 25;
    if (wctomb(0, 0) != 0)
        return 26;
    errno = 7;
    if (mbstowcs(wide, "Ab", 8) != 2 || wide[0] != 65 || wide[1] != 98 || wide[2] != 0
        || errno != 7)
        return 27;
    wide[0] = L'A';
    wide[1] = 0x80;
    wide[2] = 0;
    errno = 7;
    if (wcstombs(mb, wide, 8) != (size_t)-1 || errno != 84)
        return 28;
    memset(&st, 0, sizeof st);
    errno = 7;
    wide[0] = 0;
    if (mbrtowc(wide, "A", 1, &st) != 1 || wide[0] != 65 || errno != 7)
        return 29;
    if (btowc('A') != 65 || wctob(L'A') != 65 || mbsinit(0) != 1)
        return 30;

    errno = 7;
    zero = 0;
    gt = gmtime(&zero);
    if (!gt || gt->tm_sec != 0 || gt->tm_min != 0 || gt->tm_hour != 0
        || gt->tm_mday != 1 || gt->tm_mon != 0 || gt->tm_year != 70
        || gt->tm_wday != 4 || gt->tm_yday != 0 || gt->tm_isdst != 0
        || gt->tm_gmtoff != 0 || !gt->tm_zone || strcmp(gt->tm_zone, "GMT") != 0
        || errno != 7)
        return 31;
    errno = 7;
    if (strcmp(asctime(gt), "Thu Jan  1 00:00:00 1970\n") != 0 || errno != 7)
        return 32;
    errno = 7;
    lt = localtime(&zero);
    if (!lt || lt->tm_sec != 0 || lt->tm_min != 0 || lt->tm_hour != 19
        || lt->tm_mday != 31 || lt->tm_mon != 11 || lt->tm_year != 69
        || lt->tm_wday != 3 || lt->tm_yday != 364 || lt->tm_isdst != 0
        || lt->tm_gmtoff != -18000 || !lt->tm_zone || strcmp(lt->tm_zone, "EST") != 0
        || errno != 7)
        return 33;
    errno = 7;
    if (strcmp(ctime(&zero), "Wed Dec 31 19:00:00 1969\n") != 0 || errno != 7)
        return 34;

    memset(&when, 0, sizeof when);
    when.tm_mday = 1;
    when.tm_year = 70;
    when.tm_sec = 60;
    when.tm_isdst = 0;
    errno = 7;
    got = mktime(&when);
    if (got != 18060 || when.tm_sec != 0 || when.tm_min != 1 || when.tm_hour != 0
        || when.tm_mday != 1 || when.tm_mon != 0 || when.tm_year != 70
        || when.tm_wday != 4 || when.tm_yday != 0 || when.tm_isdst != 0
        || errno != 7)
        return 35;
    memset(&when, 0, sizeof when);
    when.tm_mday = 32;
    when.tm_year = 70;
    when.tm_isdst = -1;
    errno = 7;
    got = mktime(&when);
    if (got != 2696400 || when.tm_sec != 0 || when.tm_min != 0 || when.tm_hour != 0
        || when.tm_mday != 1 || when.tm_mon != 1 || when.tm_year != 70
        || when.tm_wday != 0 || when.tm_yday != 31 || when.tm_isdst != 0
        || when.tm_gmtoff != -18000 || !when.tm_zone
        || strcmp(when.tm_zone, "EST") != 0 || errno != 7)
        return 36;

    gt = gmtime(&zero);
    errno = 7;
    n = strftime(buf, sizeof buf,
        "%Y-%m-%d %H:%M:%S %a %A %b %B %Z %%", gt);
    if (n != 50 || errno != 7
        || strcmp(buf, "1970-01-01 00:00:00 Thu Thursday Jan January GMT %") != 0)
        return 37;
    memset(tiny, 0x5a, sizeof tiny);
    errno = 7;
    n = strftime(tiny, sizeof tiny, "%Y-%m-%d", gt);
    if (n != 0 || errno != 7 || (unsigned char)tiny[0] != 0x5a
        || (unsigned char)tiny[3] != 0x5a)
        return 38;
    errno = 7;
    if (difftime(100, 40) != 60.0 || errno != 7)
        return 39;
    errno = 7;
    now = 0;
    got = time(&now);
    if (got != now || got < 1700000000 || errno != 7)
        return 40;
    errno = 7;
    if (time(0) < 1700000000 || errno != 7)
        return 41;
    errno = 7;
    if (clock() < 0 || errno != 7)
        return 42;

    seq[0] = 5;
    seq[1] = 1;
    seq[2] = 4;
    seq[3] = 2;
    seq[4] = 3;
    errno = 7;
    qsort(seq, 5, sizeof seq[0], icmp);
    if (seq[0] != 1 || seq[1] != 2 || seq[2] != 3 || seq[3] != 4 || seq[4] != 5
        || errno != 7)
        return 43;
    key = 4;
    found = bsearch(&key, seq, 5, sizeof seq[0], icmp);
    if (!found || *found != 4 || found[-1] != 3 || errno != 7)
        return 44;
    key = 9;
    if (bsearch(&key, seq, 5, sizeof seq[0], icmp) != 0)
        return 45;
    if (bsearch(&key, 0, 0, sizeof key, icmp) != 0)
        return 46;

    errno = 7;
    env = getenv("FILTCC_NO_SUCH");
    if (env || errno != 7)
        return 47;
    errno = 7;
    env = getenv("FILTCC_C99");
    if (!env || env[0] != 'h' || env[1] != 'i' || env[2] != 0 || env[-1] != '='
        || errno != 7)
        return 48;

    errno = 7;
    prev = signal(SIGUSR1, SIG_IGN);
    if (prev != SIG_DFL || errno != 7)
        return 49;
    errno = 7;
    if (raise(SIGUSR1) != 0 || errno != 7)
        return 50;
    errno = 7;
    prev = signal(99, SIG_IGN);
    if (prev != SIG_ERR || errno != 22)
        return 51;

    errno = 7;
    if (system(0) != 1 || errno != 7)
        return 52;
    errno = 7;
    if (system("true") != 0 || errno != 7)
        return 53;
    errno = 7;
    if (system("false") != 256 || errno != 7)
        return 54;
    errno = 7;
    if (system("exit 3") != 768 || errno != 7)
        return 55;

    hopped = 0;
    if (setjmp(jb) == 0) {
        hopped = 1;
        hop(jb);
        return 56;
    }
    if (hopped != 1)
        return 57;

    errno = 7;
    for (i = 0; i < 8; i++)
        wsmall[i] = 0x5a5a;
    n = (size_t)swprintf(wide, 16, L"n=%d%%", 7);
    if (n != 4 || wide[0] != L'n' || wide[1] != L'=' || wide[2] != L'7'
        || wide[3] != L'%' || wide[4] != 0 || errno != 7)
        return 58;
    if (swprintf(wsmall, 8, L"%q", 1) != -1 || wsmall[0] != 0x5a5a)
        return 59;

    ready = 1;
    return 0;
}
