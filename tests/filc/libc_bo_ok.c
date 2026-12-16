#include <errno.h>

unsigned short htons(unsigned short);
unsigned short ntohs(unsigned short);
unsigned htonl(unsigned);
unsigned ntohl(unsigned);
char *ctermid(char *);
int syncfs(int);
char *mktemp(char *);
void *rawmemchr(const void *, int);
void *memfrob(void *, unsigned long);
int open(const char *, int, unsigned);
int close(int);
int getpid(void);
long write(int, const void *, unsigned long);

static void scopy(char *d, const char *s)
{
    int i = 0;

    while (s[i]) {
        d[i] = s[i];
        i++;
    }
    d[i] = 0;
}

static int seq(const char *a, const char *b)
{
    int i = 0;

    if (!a || !b)
        return 0;
    while (a[i] && a[i] == b[i])
        i++;
    return a[i] == 0 && b[i] == 0;
}

static int prefix(const char *a, const char *b, int n)
{
    int i;

    for (i = 0; i < n; i++)
        if (a[i] != b[i])
            return 0;
    return 1;
}

/* Network order, a raw scan, a frobbing xor, and a temporary name. */
int main(void)
{
    unsigned short (*hs)(unsigned short);
    unsigned (*hl)(unsigned);
    void *(*rm)(const void *, int);
    void *(*fr)(void *, unsigned long);
    char *name;
    char term[9];
    char tmpl[32];
    char tmpl2[32];
    char fro[4];
    char raw[6];
    int fd;
    int i;
    int changed;

    hs = htons;
    hl = htonl;
    if (hs(0x0102) != 0x0201 || ntohs(0x0201) != 0x0102)
        return 1;
    if (htons(0) != 0 || htons(0xffff) != 0xffff)
        return 2;
    if (hl(0x01020304u) != 0x04030201u || ntohl(0x04030201u) != 0x01020304u)
        return 3;
    if (htonl(0) != 0 || ntohl(0xffffffffu) != 0xffffffffu)
        return 4;

    if (!seq(ctermid(0), "/dev/tty"))
        return 5;
    term[0] = 'Z';
    if (!seq(ctermid(term), "/dev/tty") || !seq(term, "/dev/tty"))
        return 6;

    fd = open("/tmp", 0, 0);
    if (fd < 0)
        return 7;
    errno = 7;
    if (syncfs(fd) != 0 || errno != 7) {
        close(fd);
        return 8;
    }
    close(fd);
    errno = 7;
    if (syncfs(-1) != -1 || errno != 9)
        return 9;

    scopy(tmpl, "/tmp/filtcc-bo-XXXXXX");
    errno = 7;
    name = mktemp(tmpl);
    if (name != tmpl || !prefix(tmpl, "/tmp/filtcc-bo-", 15))
        return 10;
    changed = 0;
    for (i = 0; i < 6; i++) {
        if (tmpl[15 + i] == 0)
            return 11;
        if (tmpl[15 + i] != 'X')
            changed = 1;
    }
    if (!changed || tmpl[21] != 0)
        return 12;
    errno = 7;
    if (open(tmpl, 0, 0) >= 0 || errno != 2)
        return 13;

    scopy(tmpl2, "/tmp/filtcc-bo-XXXXXX");
    if (mktemp(tmpl2) != tmpl2 || seq(tmpl, tmpl2))
        return 14;

    scopy(tmpl, "abcdef");
    errno = 7;
    if (mktemp(tmpl) != tmpl || tmpl[0] != 0 || errno != 22)
        return 15;
    scopy(tmpl, "abc");
    errno = 7;
    if (mktemp(tmpl) != tmpl || tmpl[0] != 0 || errno != 22)
        return 16;

    raw[0] = 'a';
    raw[1] = 'b';
    raw[2] = 'X';
    raw[3] = 'b';
    raw[4] = 0;
    raw[5] = 'Z';
    rm = rawmemchr;
    if (rm(raw, 'b') != raw + 1)
        return 17;
    if (rawmemchr(raw, 0) != raw + 4)
        return 18;
    if (rawmemchr(raw, 'X') != raw + 2)
        return 19;

    fro[0] = 'A';
    fro[1] = 'B';
    fro[2] = 'C';
    fro[3] = 'D';
    fr = memfrob;
    if (fr(fro, 0) != fro || fro[0] != 'A')
        return 20;
    if (memfrob(fro, 4) != fro)
        return 21;
    if (fro[0] == 'A' && fro[1] == 'B')
        return 22;
    memfrob(fro, 4);
    if (fro[0] != 'A' || fro[1] != 'B' || fro[2] != 'C' || fro[3] != 'D')
        return 23;

    if (write(1, "ok\n", 3) != 3)
        return 24;
    return 0;
}
