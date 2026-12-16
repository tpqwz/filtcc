#include <unistd.h>
#include <wchar.h>

int wcwidth(wchar_t wc);
int wcswidth(const wchar_t *s, size_t n);

/* Width is the C locale. A copy stops at the buffer and still returns the length. */
int main(void)
{
    wchar_t buf[4];
    wchar_t full[4];
    wchar_t one[1];
    int (*w)(wchar_t);
    int (*sw)(const wchar_t *, size_t);
    size_t (*cp)(wchar_t *, const wchar_t *, size_t);
    size_t (*ct)(wchar_t *, const wchar_t *, size_t);

    if (sizeof(wchar_t) != 4)
        return 2;
    if (wcwidth(L'a') != 1 || wcwidth(0) != 0 || wcwidth(L' ') != 1
        || wcwidth(L'~') != 1)
        return 3;
    if (wcwidth(L'\n') != -1 || wcwidth(L'\t') != -1 || wcwidth(127) != -1)
        return 4;
    if (wcwidth(128) != -1 || wcwidth(0x1100) != -1 || wcwidth(-1) != -1)
        return 5;
    if (wcswidth(L"ab", 2) != 2 || wcswidth(L"ab", 1) != 1)
        return 6;
    if (wcswidth(L"a", 5) != 1 || wcswidth(L"", 1) != 0)
        return 7;
    if (wcswidth(L"a\n", 2) != -1 || wcswidth(L"ab", 0) != 0)
        return 8;
    if (wcswidth(0, 0) != 0)
        return 9;
    one[0] = L'Z';
    if (wcswidth(one, 1) != 1)
        return 10;
    one[0] = L'\n';
    if (wcswidth(one, 4) != -1)
        return 11;
    w = wcwidth;
    sw = wcswidth;
    if (w(L'Q') != 1 || sw(L"Q", 4) != 1)
        return 12;

    if (wcslcpy(buf, L"hello", 4) != 5)
        return 13;
    if (buf[0] != L'h' || buf[1] != L'e' || buf[2] != L'l' || buf[3] != 0)
        return 14;
    buf[0] = L'Q';
    if (wcslcpy(buf, L"ab", 0) != 2 || buf[0] != L'Q')
        return 15;
    if (wcslcpy(0, L"ab", 0) != 2)
        return 16;

    buf[0] = L'x';
    buf[1] = L'y';
    buf[2] = 0;
    if (wcslcat(buf, L"hello", 4) != 7)
        return 17;
    if (buf[0] != L'x' || buf[1] != L'y' || buf[2] != L'h' || buf[3] != 0)
        return 18;
    full[0] = L'a';
    full[1] = L'b';
    full[2] = L'c';
    full[3] = L'd';
    if (wcslcat(full, L"Z", 4) != 5 || full[0] != L'a' || full[3] != L'd')
        return 19;
    if (wcslcat(0, L"Z", 0) != 1)
        return 20;
    buf[0] = 0;
    if (wcslcat(buf, L"ab", 4) != 2 || buf[0] != L'a' || buf[1] != L'b'
        || buf[2] != 0)
        return 21;

    cp = wcslcpy;
    ct = wcslcat;
    if (cp(buf, L"z", 4) != 1 || buf[0] != L'z' || buf[1] != 0)
        return 22;
    if (ct(buf, L"y", 4) != 2 || buf[0] != L'z' || buf[1] != L'y'
        || buf[2] != 0)
        return 23;
    if (write(1, "ok\n", 3) != 3)
        return 24;
    return 0;
}
