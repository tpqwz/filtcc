#include <errno.h>

int socket(int, int, int);
int socketpair(int, int, int, int *);
int bind(int, const void *, unsigned);
int listen(int, int);
int accept(int, void *, unsigned *);
int accept4(int, void *, unsigned *, int);
int connect(int, const void *, unsigned);
long send(int, const void *, unsigned long, int);
long sendto(int, const void *, unsigned long, int, const void *, unsigned);
long recv(int, void *, unsigned long, int);
long recvfrom(int, void *, unsigned long, int, void *, unsigned *);
long sendmsg(int, const void *, int);
long recvmsg(int, void *, int);
int fcntl(int, int, long);
int getpid(void);
void *memset(void *, int, unsigned long);
long write(int, const void *, unsigned long);

struct sk_iov {
    void *base;
    unsigned long len;
};

struct sk_msg {
    void *name;
    unsigned int namelen;
    int pad;
    struct sk_iov *iov;
    unsigned long iovlen;
    void *control;
    unsigned long controllen;
    int flags;
};

typedef char sk_msg_ok[(sizeof(struct sk_msg) == 56) ? 1 : -1];

static void set_addr(unsigned char *a, int tag, int pid)
{
    int i;

    for (i = 0; i < 8; i++)
        a[i] = 0;
    a[0] = 1;
    a[3] = 's';
    a[4] = (unsigned char)pid;
    a[5] = (unsigned char)(pid >> 8);
    a[6] = (unsigned char)(pid >> 16);
    a[7] = (unsigned char)tag;
}

/* Stream and datagram sockets, including one abstract accept. */
int main(void)
{
    int sv[2];
    int a, b, lst, cl, ac, ac4, cl2;
    int (*sp)(int, int, int, int *);
    unsigned char ab[8], ac_addr[8], alisten[8], from[16], gotaddr[110];
    unsigned int fl, sl;
    char buf[4];
    char pay[2];
    char got[4];
    char ch;
    struct sk_iov iv, iv2;
    struct sk_msg msg, msg2;
    int pid;

    pid = getpid();
    sp = socketpair;
    errno = 7;
    if (sp(1, 1, 0, sv) != 0 || errno != 7)
        return 1;
    if (send(sv[0], 0, 0, 0) != 0)
        return 2;
    if (send(sv[0], "hi", 2, 0) != 2)
        return 3;
    buf[0] = buf[1] = 0;
    if (recv(sv[1], buf, 4, 0) != 2 || buf[0] != 'h' || buf[1] != 'i')
        return 4;

    set_addr(ab, 1, pid);
    set_addr(ac_addr, 2, pid);
    a = socket(1, 2, 0);
    b = socket(1, 2, 0);
    if (a < 0 || b < 0)
        return 5;
    if (bind(a, ab, 8) != 0 || bind(b, ac_addr, 8) != 0)
        return 6;
    if (sendto(a, "xy", 2, 0, ac_addr, 8) != 2)
        return 7;
    fl = 8;
    buf[0] = 0;
    if (recvfrom(b, buf, 4, 0, from, &fl) != 2 || buf[0] != 'x' || buf[1] != 'y')
        return 8;
    if (fl < 2 || from[0] != 1)
        return 9;

    set_addr(alisten, 3, pid);
    lst = socket(1, 1, 0);
    if (lst < 0 || bind(lst, alisten, 8) != 0 || listen(lst, 4) != 0)
        return 10;
    cl = socket(1, 1, 0);
    if (cl < 0 || connect(cl, alisten, 8) != 0)
        return 11;
    ac = accept(lst, 0, 0);
    if (ac < 0)
        return 12;
    if (send(cl, "Z", 1, 0) != 1)
        return 13;
    ch = 0;
    if (recv(ac, &ch, 1, 0) != 1 || ch != 'Z')
        return 14;
    cl2 = socket(1, 1, 0);
    if (cl2 < 0 || connect(cl2, alisten, 8) != 0)
        return 15;
    sl = 110;
    memset(gotaddr, 0, sizeof gotaddr);
    ac4 = accept4(lst, gotaddr, &sl, 0x80000);
    if (ac4 < 0 || (fcntl(ac4, 1, 0) & 1) == 0)
        return 16;
    if (sl < 2 || gotaddr[0] != 1)
        return 17;

    pay[0] = 'q';
    pay[1] = 'r';
    memset(&iv, 0, sizeof iv);
    memset(&msg, 0, sizeof msg);
    iv.base = pay;
    iv.len = 2;
    msg.iov = &iv;
    msg.iovlen = 1;
    if (sendmsg(sv[0], &msg, 0) != 2)
        return 18;
    memset(&iv2, 0, sizeof iv2);
    memset(&msg2, 0, sizeof msg2);
    memset(got, 0, sizeof got);
    iv2.base = got;
    iv2.len = 4;
    msg2.iov = &iv2;
    msg2.iovlen = 1;
    if (recvmsg(sv[1], &msg2, 0) != 2 || got[0] != 'q' || got[1] != 'r')
        return 19;
    if (write(1, "ok\n", 3) != 3)
        return 20;
    return 0;
}
