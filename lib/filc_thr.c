/* filc_thr.c - clone, join, and futex mutexes for -filc -nostdlib.
 * Compiled without -filc. The checked names live in filc_libpthread.c.
 * A new thread gets its own copy of the executable TLS image. The
 * collector does not suspend these threads or scan their stacks.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 */
typedef unsigned long size_t;

extern long filc_syscall(long n, long a, long b, long c, long d, long e, long f);
extern void *filc_cover(void *payload, size_t size, unsigned flags);
extern void filc_set_ret(void *lower);
extern void *filc_get_ret(void);
extern void filc_panic(const char *msg);
extern void filc_call_push(void);
extern void filc_call_set(int idx, void *lower);
extern void *filc_call_get(int idx);
extern void filc_call_pop(void);

struct filc_thread {
    struct filc_thread *next;
    void *fn;
    void *arg;
    void *arg_lower;
    void *result;
    void *result_lower;
    volatile int tid;
    int joined;
    unsigned char *stack;
    unsigned long stack_len;
    unsigned char *tls;
    unsigned long tls_len;
};

static struct filc_thread *filc_threads;
static volatile int filc_gate;
static unsigned char *filc_tls_bytes;
static unsigned long filc_tls_filesz;
static unsigned long filc_tls_span;
static int filc_tls_ready;
static int filc_tls_failed;

static int filc_thr_cas(volatile int *p, int old, int newv)
{
    unsigned char ok;
    __asm__ __volatile__(
        "lock cmpxchgl %3, %1\n"
        "sete %0\n"
        : "=r"(ok), "+m"(*p), "+a"(old)
        : "r"(newv)
        : "memory");
    return ok;
}

static void filc_thr_lock(void)
{
    for (;;) {
        if (filc_thr_cas(&filc_gate, 0, 1))
            return;
        filc_syscall(202, (long)&filc_gate, 0, 1, 0, 0, 0);
    }
}

static void filc_thr_unlock(void)
{
    __asm__ __volatile__("" : : : "memory");
    filc_gate = 0;
    filc_syscall(202, (long)&filc_gate, 1, 1, 0, 0, 0);
}

static unsigned long filc_thr_pages(unsigned long n)
{
    return (n + 4095ul) & ~4095ul;
}

static void filc_thr_unmap(void *p, unsigned long n)
{
    if (p && n)
        filc_syscall(11, (long)p, (long)n, 0, 0, 0, 0);
}

static void *filc_thr_map(unsigned long n)
{
    long p = filc_syscall(9, 0, (long)n, 3, 0x22, -1, 0);
    if (p < 0)
        return 0;
    return (void *)p;
}

static void filc_thr_bzero(unsigned char *p, unsigned long n)
{
    unsigned long i;
    for (i = 0; i < n; i++)
        p[i] = 0;
}

static void filc_thr_bcopy(unsigned char *d, const unsigned char *s, unsigned long n)
{
    unsigned long i;
    for (i = 0; i < n; i++)
        d[i] = s[i];
}

/* PT_TLS from /proc/self/exe. The child copies these initial bytes.
 * It does not copy the caller's current thread-local values. */
static int filc_thr_load_tls(void)
{
    unsigned char eh[64];
    unsigned char ph[56];
    long fd;
    unsigned short entsz, nph;
    unsigned long phoff, i, off, filesz, memsz, align, span;
    unsigned char *buf;
    unsigned long buf_len;
    if (filc_tls_ready)
        return 0;
    if (filc_tls_failed)
        return -1;
    fd = filc_syscall(257, -100, (long)"/proc/self/exe", 0x80000, 0, 0, 0);
    if (fd < 0) {
        filc_tls_failed = 1;
        return -1;
    }
    if (filc_syscall(0, fd, (long)eh, 64, 0, 0, 0) != 64
        || eh[0] != 0x7f || eh[1] != 'E' || eh[2] != 'L' || eh[3] != 'F') {
        filc_syscall(3, fd, 0, 0, 0, 0, 0);
        filc_tls_failed = 1;
        return -1;
    }
    phoff = *(unsigned long *)(eh + 32);
    entsz = *(unsigned short *)(eh + 54);
    nph = *(unsigned short *)(eh + 56);
    if (entsz < 56 || nph == 0 || nph > 64) {
        filc_syscall(3, fd, 0, 0, 0, 0, 0);
        filc_tls_failed = 1;
        return -1;
    }
    off = filesz = memsz = align = 0;
    for (i = 0; i < nph; i++) {
        if (filc_syscall(8, fd, (long)(phoff + i * entsz), 0, 0, 0, 0) < 0)
            break;
        if (filc_syscall(0, fd, (long)ph, 56, 0, 0, 0) != 56)
            break;
        if (*(unsigned int *)ph == 7) {
            off = *(unsigned long *)(ph + 8);
            filesz = *(unsigned long *)(ph + 32);
            memsz = *(unsigned long *)(ph + 40);
            align = *(unsigned long *)(ph + 48);
            break;
        }
    }
    if (align == 0 || memsz == 0 || memsz > 1024ul * 1024 || filesz > memsz
        || align > 4096 || (align & (align - 1)) != 0) {
        filc_syscall(3, fd, 0, 0, 0, 0, 0);
        filc_tls_failed = 1;
        return -1;
    }
    span = memsz + ((-memsz) & (align - 1));
    buf = 0;
    buf_len = 0;
    if (filesz) {
        buf_len = filc_thr_pages(filesz);
        buf = filc_thr_map(buf_len);
        if (!buf
            || filc_syscall(8, fd, (long)off, 0, 0, 0, 0) < 0
            || filc_syscall(0, fd, (long)buf, (long)filesz, 0, 0, 0) != (long)filesz) {
            filc_thr_unmap(buf, buf_len);
            filc_syscall(3, fd, 0, 0, 0, 0, 0);
            filc_tls_failed = 1;
            return -1;
        }
    }
    filc_syscall(3, fd, 0, 0, 0, 0, 0);
    filc_tls_bytes = buf;
    filc_tls_filesz = filesz;
    filc_tls_span = span;
    filc_tls_ready = 1;
    return 0;
}

void filc_thr_run(struct filc_thread *t)
{
    void *(*fn)(void *) = t->fn;
    void *arg = t->arg;
    void *ret;
    filc_call_push();
    filc_call_set(0, t->arg_lower);
    ret = fn(arg);
    t->result = ret;
    t->result_lower = filc_get_ret();
    filc_call_pop();
    filc_syscall(60, 0, 0, 0, 0, 0, 0);
    for (;;)
        ;
}

/* filc_syscall's last instruction is ret. The child stack is 8 mod 16
 * so that ret leaves it 0 mod 16 and the call below is aligned.
 * Word 0 is this entry. Word 2 is the thread, which ret leaves at 8(%rsp). */
asm(
    ".text\n"
    ".globl filc_thr_entry\n"
    "filc_thr_entry:\n"
    "mov 8(%rsp), %rdi\n"
    "call filc_thr_run\n"
    "mov $60, %eax\n"
    "xor %edi, %edi\n"
    "syscall\n"
);

extern void filc_thr_entry(void);

static void filc_thr_unlink(struct filc_thread *t)
{
    struct filc_thread **p = &filc_threads;
    while (*p) {
        if (*p == t) {
            *p = t->next;
            return;
        }
        p = &(*p)->next;
    }
}

void *filc_thr_create(void *fn, void *arg)
{
    void *lower;
    struct filc_thread *t;
    unsigned char *stack;
    unsigned char *tls;
    unsigned char *sp;
    unsigned long tls_len;
    long rc;
    lower = filc_call_get(1);
    filc_thr_lock();
    if (filc_thr_load_tls() != 0) {
        filc_thr_unlock();
        return 0;
    }
    t = filc_thr_map(4096);
    stack = filc_thr_map(256 * 1024);
    tls_len = filc_thr_pages(filc_tls_span + 8);
    tls = filc_thr_map(tls_len);
    if (!t || !stack || !tls) {
        filc_thr_unmap(t, 4096);
        filc_thr_unmap(stack, 256 * 1024);
        filc_thr_unmap(tls, tls_len);
        filc_thr_unlock();
        return 0;
    }
    filc_thr_bzero((unsigned char *)t, sizeof *t);
    filc_thr_bzero(tls, filc_tls_span + 8);
    if (filc_tls_filesz)
        filc_thr_bcopy(tls, filc_tls_bytes, filc_tls_filesz);
    *(void **)(tls + filc_tls_span) = tls + filc_tls_span;
    if (filc_syscall(10, (long)stack, 4096, 0, 0, 0, 0) < 0) {
        filc_thr_unmap(t, 4096);
        filc_thr_unmap(stack, 256 * 1024);
        filc_thr_unmap(tls, tls_len);
        filc_thr_unlock();
        return 0;
    }
    t->fn = fn;
    t->arg = arg;
    t->arg_lower = lower;
    t->stack = stack;
    t->stack_len = 256 * 1024;
    t->tls = tls;
    t->tls_len = tls_len;
    t->next = filc_threads;
    filc_threads = t;
    /* high end is page aligned. 24 bytes leaves sp == 8 (mod 16). */
    sp = stack + (256 * 1024) - 24;
    *(void **)sp = (void *)filc_thr_entry;
    *(void **)(sp + 8) = 0;
    *(void **)(sp + 16) = t;
    rc = filc_syscall(56, 0x3d0f00, (long)sp, (long)&t->tid, (long)&t->tid,
        (long)(tls + filc_tls_span), 0);
    if (rc <= 0) {
        filc_thr_unlink(t);
        filc_thr_unmap(t, 4096);
        filc_thr_unmap(stack, 256 * 1024);
        filc_thr_unmap(tls, tls_len);
        filc_thr_unlock();
        return 0;
    }
    filc_thr_unlock();
    filc_cover(t, 0, 0);
    filc_set_ret(t);
    return t;
}

void *filc_thr_join(unsigned long id)
{
    struct filc_thread *t;
    void *result;
    void *lower;
    filc_thr_lock();
    t = 0;
    {
        struct filc_thread *p;
        for (p = filc_threads; p; p = p->next) {
            if ((unsigned long)p == id) {
                t = p;
                break;
            }
        }
    }
    if (!t || t->joined) {
        filc_thr_unlock();
        filc_panic("bad capability");
    }
    t->joined = 1;
    filc_thr_unlock();
    while (*(volatile int *)&t->tid != 0)
        filc_syscall(202, (long)&t->tid, 0, t->tid, 0, 0, 0);
    result = t->result;
    lower = t->result_lower;
    filc_thr_unmap(t->stack, t->stack_len);
    filc_thr_unmap(t->tls, t->tls_len);
    t->stack = 0;
    t->tls = 0;
    filc_set_ret(lower);
    return result;
}

unsigned long filc_thr_self(void)
{
    long id = filc_syscall(186, 0, 0, 0, 0, 0, 0);
    if (id < 0)
        return 0;
    return (unsigned long)id;
}

/* 16-byte mutex: lock word, owner tid, recursion count, kind.
 * Kind 1 is recursive. A zeroed static mutex is kind 0. */
struct filc_mu {
    volatile int lock;
    int owner;
    int count;
    int kind;
};

int filc_thr_mu_init(void *m, int kind)
{
    struct filc_mu *u = m;

    u->lock = 0;
    u->owner = 0;
    u->count = 0;
    u->kind = kind;
    return 0;
}

int filc_thr_mu_lock(void *m)
{
    struct filc_mu *u = m;
    int self = (int)filc_thr_self();

    for (;;) {
        if (filc_thr_cas(&u->lock, 0, 1)) {
            u->owner = self;
            u->count = 1;
            return 0;
        }
        if (u->kind == 1 && u->owner == self) {
            u->count++;
            return 0;
        }
        filc_syscall(202, (long)&u->lock, 0, 1, 0, 0, 0);
    }
}

int filc_thr_mu_unlock(void *m)
{
    struct filc_mu *u = m;

    if (u->kind == 1 && u->count > 1) {
        u->count--;
        return 0;
    }
    u->owner = 0;
    u->count = 0;
    __asm__ __volatile__("" : : : "memory");
    u->lock = 0;
    filc_syscall(202, (long)&u->lock, 1, 1, 0, 0, 0);
    return 0;
}

int filc_thr_mu_trylock(void *m)
{
    struct filc_mu *u = m;
    int self = (int)filc_thr_self();

    if (filc_thr_cas(&u->lock, 0, 1)) {
        u->owner = self;
        u->count = 1;
        return 0;
    }
    if (u->kind == 1 && u->owner == self) {
        u->count++;
        return 0;
    }
    return 16;
}

int filc_thr_mu_destroy(void *m)
{
    struct filc_mu *u = m;

    u->lock = 0;
    u->owner = 0;
    u->count = 0;
    u->kind = 0;
    return 0;
}

/* id is the thread object or its kernel tid. A zero id matches neither. */
static struct filc_thread *filc_thr_lookup(unsigned long id)
{
    struct filc_thread *p;

    if (!id)
        return 0;
    for (p = filc_threads; p; p = p->next) {
        if ((unsigned long)p == id || (unsigned long)p->tid == id)
            return p;
    }
    return 0;
}

/* 0 is fresh, 2 is running, anything else is already finished. */
int filc_thr_once_claim(volatile int *once)
{
    for (;;) {
        int v = *once;

        if (v == 2) {
            filc_syscall(202, (long)once, 0, 2, 0, 0, 0);
            continue;
        }
        if (v != 0)
            return 0;
        if (filc_thr_cas(once, 0, 2))
            return 1;
    }
}

void filc_thr_once_finish(volatile int *once)
{
    __asm__ __volatile__("" : : : "memory");
    *once = 1;
    filc_syscall(202, (long)once, 1, 2147483647, 0, 0, 0);
}

int filc_thr_kill(unsigned long id, int sig)
{
    struct filc_thread *t;
    int tid;
    long pid, r;

    filc_thr_lock();
    t = filc_thr_lookup(id);
    tid = t ? t->tid : 0;
    filc_thr_unlock();
    if (!t || tid <= 0)
        return 3;
    pid = filc_syscall(39, 0, 0, 0, 0, 0, 0);
    if (pid < 0)
        return (int)-pid;
    r = filc_syscall(234, pid, tid, sig, 0, 0, 0);
    if (r < 0)
        return (int)-r;
    return 0;
}

/* Bytes 0..7 are the stack address. Bytes 8..15 are its length. */
int filc_thr_attr_fill(unsigned long id, unsigned char *attr)
{
    struct filc_thread *t;
    unsigned long base, len;
    int i;

    filc_thr_lock();
    t = filc_thr_lookup(id);
    if (!t) {
        filc_thr_unlock();
        return 3;
    }
    base = (unsigned long)t->stack;
    len = t->stack_len;
    filc_thr_unlock();
    for (i = 0; i < 56; i++)
        attr[i] = 0;
    for (i = 0; i < 8; i++) {
        attr[i] = (unsigned char)(base >> (8 * i));
        attr[8 + i] = (unsigned char)(len >> (8 * i));
    }
    return 0;
}
