#include <errno.h>
#include <locale.h>
#include <unistd.h>
#include <wchar.h>

extern double wcstod_l(const wchar_t *, wchar_t **, locale_t);
extern float wcstof_l(const wchar_t *, wchar_t **, locale_t);
extern long double wcstold_l(const wchar_t *, wchar_t **, locale_t);

/* The locale pointer is not read. The value matches the plain converter. */
int main(void)
{
    wchar_t hold[2];
    wchar_t *end;
    double d;
    float f;
    long double ld;
    double (*fd)(const wchar_t *, wchar_t **, locale_t);
    locale_t nowhere = (locale_t)1;

    errno = 7;
    d = wcstod_l(L"1.5e1tail", &end, nowhere);
    if (d != 15.0 || !end || *end != L't' || errno != 7)
        return 2;
    if (wcstod(L"1.5e1tail", &end) != 15.0 || *end != L't')
        return 3;
    errno = 7;
    f = wcstof_l(L"2.5", &end, 0);
    if (f != 2.5f || !end || *end != 0 || errno != 7)
        return 4;
    if (wcstof(L"2.5", &end) != 2.5f)
        return 5;
    errno = 7;
    ld = wcstold_l(L"3.25", &end, nowhere);
    if (ld != 3.25L || !end || *end != 0 || errno != 7)
        return 6;
    if (wcstold(L"3.25", &end) != 3.25L)
        return 7;
    if (wcstod_l(L"1.5", 0, nowhere) != 1.5)
        return 8;
    hold[0] = L'Q';
    hold[1] = 0;
    end = hold;
    errno = 7;
    d = wcstod_l(L"abc", &end, 0);
    if (d != 0.0 || end == hold || !end || *end != L'a' || errno != 7)
        return 9;
    fd = wcstod_l;
    if (fd(L"4", 0, nowhere) != 4.0)
        return 10;
    if (write(1, "ok\n", 3) != 3)
        return 11;
    return 0;
}
