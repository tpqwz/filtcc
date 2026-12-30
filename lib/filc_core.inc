/* Included by filc_rt.c. Raw pages, the object table, the lock,
 * cover and check, heap allocation, and global initializers. */

/* The runtime must not call the symbols malloc, calloc, realloc, or
 * free. A libc compiled with -filc defines those names, and the
 * dynamic linker would send the runtime back into that libc. Pages
 * come from the kernel instead. */
long filc_syscall(long n, long a, long b, long c, long d, long e, long f);

struct filc_raw_hdr {
    size_t size;
    /* Mapping length for a page-backed block. A slab block stores its
     * size class with FILC_RAW_SLAB set. */
    size_t map;
};

#define FILC_RAW_SLAB ((size_t)1 << 63)
#define FILC_RAW_CLASSES 304
#define FILC_RAW_MAX 16384
#define FILC_RAW_CHUNK ((size_t)256 * 1024)

static void *filc_raw_free_list[FILC_RAW_CLASSES];
static char *filc_raw_cur;
static size_t filc_raw_left;
static int filc_raw_busy;

static void filc_raw_acquire(void);
static void filc_raw_release(void);
static void *filc_raw_memcpy(void *d, const void *s, size_t n);
static void *filc_raw_memset(void *d, int c, size_t n);

/* 16-byte steps up to 4 KiB, then 256-byte steps up to 16 KiB. */
static unsigned filc_raw_class(size_t n)
{
    if (n <= 4096)
        return (unsigned)((n + 15) / 16 - 1);
    return 256 + (unsigned)((n - 4096 + 255) / 256 - 1);
}

static size_t filc_raw_class_size(unsigned c)
{
    if (c < 256)
        return (size_t)(c + 1) * 16;
    return 4096 + (size_t)(c - 256 + 1) * 256;
}

static void *filc_raw_mmap(size_t n)
{
    long p;
    p = filc_syscall(9, 0, (long)n, 3, 0x22, -1, 0);
    if (p < 0)
        return NULL;
    return (void *)p;
}

static void filc_raw_munmap(void *p, size_t n)
{
    if (p && n)
        filc_syscall(11, (long)p, (long)n, 0, 0, 0, 0);
}

static size_t filc_raw_maplen(size_t n)
{
    size_t total, page;
    page = 4096;
    if (n > (size_t)-1 - sizeof(struct filc_raw_hdr) - page)
        return 0;
    total = n + sizeof(struct filc_raw_hdr);
    return (total + page - 1) & ~(page - 1);
}

/* Small blocks come from size-class free lists carved out of larger
 * mappings. A recycled block is cleared, so every block starts zeroed
 * as a fresh mapping did. */
static void *filc_raw_malloc(size_t n)
{
    size_t map, need;
    char *block;
    struct filc_raw_hdr *h;
    unsigned c;
    void *p;
    if (n == 0)
        n = 1;
    if (n > FILC_RAW_MAX) {
        map = filc_raw_maplen(n);
        if (!map)
            return NULL;
        block = filc_raw_mmap(map);
        if (!block)
            return NULL;
        h = (struct filc_raw_hdr *)block;
        h->size = n;
        h->map = map;
        return block + sizeof(*h);
    }
    c = filc_raw_class(n);
    need = sizeof(*h) + filc_raw_class_size(c);
    filc_raw_acquire();
    p = filc_raw_free_list[c];
    if (p) {
        filc_raw_free_list[c] = *(void **)p;
        filc_raw_release();
        filc_raw_memset(p, 0, filc_raw_class_size(c));
        h = (struct filc_raw_hdr *)p - 1;
        h->size = n;
        return p;
    }
    if (filc_raw_left < need) {
        block = filc_raw_mmap(FILC_RAW_CHUNK);
        if (!block) {
            filc_raw_release();
            return NULL;
        }
        filc_raw_cur = block;
        filc_raw_left = FILC_RAW_CHUNK;
    }
    h = (struct filc_raw_hdr *)filc_raw_cur;
    filc_raw_cur += need;
    filc_raw_left -= need;
    filc_raw_release();
    h->size = n;
    h->map = FILC_RAW_SLAB | c;
    return (char *)h + sizeof(*h);
}

static void filc_raw_free(void *p)
{
    struct filc_raw_hdr *h;
    unsigned c;
    if (!p)
        return;
    h = (struct filc_raw_hdr *)p - 1;
    if (h->map & FILC_RAW_SLAB) {
        c = (unsigned)(h->map & ~FILC_RAW_SLAB);
        filc_raw_acquire();
        *(void **)p = filc_raw_free_list[c];
        filc_raw_free_list[c] = p;
        filc_raw_release();
        return;
    }
    filc_raw_munmap(h, h->map);
}

static void *filc_raw_calloc(size_t n, size_t s)
{
    if (n && s > (size_t)-1 / n)
        return NULL;
    return filc_raw_malloc(n * s);
}

static void *filc_raw_realloc(void *p, size_t n)
{
    struct filc_raw_hdr *h;
    size_t cap;
    void *np;
    if (!p)
        return filc_raw_malloc(n);
    h = (struct filc_raw_hdr *)p - 1;
    if (h->map & FILC_RAW_SLAB)
        cap = filc_raw_class_size((unsigned)(h->map & ~FILC_RAW_SLAB));
    else
        cap = h->map - sizeof(*h);
    if (n && n <= cap) {
        if (n > h->size)
            filc_raw_memset((char *)p + h->size, 0, n - h->size);
        h->size = n;
        return p;
    }
    np = filc_raw_malloc(n);
    if (!np)
        return NULL;
    filc_raw_memcpy(np, p, h->size < n ? h->size : n);
    filc_raw_free(p);
    return np;
}

#define malloc filc_raw_malloc
#define calloc filc_raw_calloc
#define realloc filc_raw_realloc
#define free filc_raw_free

/* Same rule for the byte functions. A libc compiled with -filc
 * defines the public names, and this file is not compiled with
 * -filc, so it must not enter those bodies. */
/* Unaligned word access for the byte loops below. */
typedef unsigned long filc_word __attribute__((may_alias, aligned(1)));

static void *filc_raw_memcpy(void *d, const void *s, size_t n)
{
    unsigned char *dd = d;
    const unsigned char *ss = s;
    size_t i;
    for (i = 0; i + sizeof(filc_word) <= n; i += sizeof(filc_word))
        *(filc_word *)(dd + i) = *(const filc_word *)(ss + i);
    for (; i < n; i++)
        dd[i] = ss[i];
    return d;
}

static void *filc_raw_memmove(void *d, const void *s, size_t n)
{
    unsigned char *dd = d;
    const unsigned char *ss = s;
    size_t i;
    if (dd == ss || n == 0)
        return d;
    if (dd < ss) {
        for (i = 0; i + sizeof(filc_word) <= n; i += sizeof(filc_word))
            *(filc_word *)(dd + i) = *(const filc_word *)(ss + i);
        for (; i < n; i++)
            dd[i] = ss[i];
    } else {
        i = n;
        while (i >= sizeof(filc_word)) {
            i -= sizeof(filc_word);
            *(filc_word *)(dd + i) = *(const filc_word *)(ss + i);
        }
        while (i > 0) {
            i--;
            dd[i] = ss[i];
        }
    }
    return d;
}

static void *filc_raw_memset(void *d, int c, size_t n)
{
    unsigned char *dd = d;
    unsigned long w = (unsigned char)c;
    size_t i;
    w *= 0x0101010101010101ul;
    for (i = 0; i + sizeof(filc_word) <= n; i += sizeof(filc_word))
        *(filc_word *)(dd + i) = w;
    for (; i < n; i++)
        dd[i] = (unsigned char)c;
    return d;
}

static int filc_raw_memcmp(const void *a, const void *b, size_t n)
{
    const unsigned char *aa = a, *bb = b;
    size_t i;
    for (i = 0; i < n; i++) {
        if (aa[i] != bb[i])
            return (int)aa[i] - (int)bb[i];
    }
    return 0;
}

static size_t filc_raw_cstr(const char *s)
{
    size_t n = 0;
    if (!s)
        return 0;
    while (s[n])
        n++;
    return n;
}

#define memcpy filc_raw_memcpy
#define memmove filc_raw_memmove
#define memset filc_raw_memset
#define memcmp filc_raw_memcmp
#define strlen filc_raw_cstr

#define FILC_READONLY 1
#define FILC_FUNC     2
#define FILC_HEAP     4
#define FILC_FREE     8
#define FILC_DL       16
#define FILC_MAP      32

#define FILC_MAGIC 0xF11C0B17u
#define FILC_BUCKETS 4096
#define FILC_MAX_DEPTH 128
#define FILC_MAX_PTR_ARGS 32

typedef struct filc_object {
    uint32_t magic;
    uint32_t flags;
    size_t size;
    uintptr_t *aux; /* one entry per 8 payload bytes */
    void *payload;
    struct filc_object *next;
    size_t alloc_size; /* heap bytes to charge, kept after quarantine */
    uint32_t mark;
} filc_object;

static filc_object *filc_buckets0[FILC_BUCKETS];
static filc_object **buckets = filc_buckets0;
static unsigned filc_nbuckets = FILC_BUCKETS;
static unsigned filc_nobjs;
static pthread_mutex_t filc_mu;
static pthread_once_t filc_once = PTHREAD_ONCE_INIT;

static __thread void *call_caps[FILC_MAX_DEPTH][FILC_MAX_PTR_ARGS];
/* Slots at or above call_n[depth] hold no capability. */
static __thread int call_n[FILC_MAX_DEPTH];
static __thread int call_depth;
static __thread int call_va_idx[FILC_MAX_DEPTH];
/* 1 after filc_va_cursor: this frame owns the variadic caps.
 * A v* function leaves it 0 and takes from the va_start frame. */
static __thread char call_va_own[FILC_MAX_DEPTH];
/* One entry per live va_list, keyed by its reg_save_area. depth is
 * the variadic frame. filc_call_pop drops entries for frames that
 * have returned; a later call reuses that depth index. */
struct filc_va_bind {
    void *save;
    int depth;
};
static __thread struct filc_va_bind *filc_va_binds;
static __thread int filc_va_nbinds, filc_va_bindcap;
static __thread void *filc_ret_cap;
/* Reentry from filc_cover / fprintf while publishing errno. */
static __thread int filc_in_errno;
/* Register struct returns need one lower per pointer slot. pop does not
 * clear these; the caller zeroes the count before the call. */
#define FILC_MAX_RET_CAPS 4
static __thread void *filc_ret_caps[FILC_MAX_RET_CAPS];
static __thread int filc_ret_n;

/* One registered thread. Snapshots are filled at a safepoint; the
 * collector reads them only after ack is set. */
#define FILC_STW_SIG (SIGRTMIN + 7)
typedef struct filc_thr {
    struct filc_thr *next;
    pthread_t id;
    /* Kernel ids, used to notice a thread that ended without running
     * its exit hook. Zero when unknown. */
    int pid;
    int tid;
    void *stack_lo;
    void *stack_hi;
    volatile sig_atomic_t ack;
    volatile uintptr_t sp;
    volatile int call_depth;
    volatile int ret_n;
    volatile int nregs;
    void *volatile ret_cap;
    void *volatile ret_caps[FILC_MAX_RET_CAPS];
    uintptr_t volatile regs[32];
    void *volatile caps[FILC_MAX_DEPTH][FILC_MAX_PTR_ARGS];
} filc_thr;

static filc_thr *volatile filc_threads;
static int filc_nthreads;
/* Counts publications. Unlike filc_nthreads it changes even when one
 * thread leaves and another arrives. */
static int filc_thr_seq;
/* Threads bump this around first-time publication. It must be atomic:
 * every outermost lock updates it, and a lost decrement leaves stop-the-
 * world waiting forever. */
static int filc_entering;
/* Zero, or the generation of the collection that is stopping threads. */
static volatile sig_atomic_t filc_stop;
static volatile sig_atomic_t filc_stw_ok;
static int filc_inits_done;
static pthread_mutex_t filc_thr_mu;
static struct sigaction filc_old_stw;

static __thread int filc_lock_depth;
static __thread sigset_t filc_saved_mask;
/* Nonzero while this thread is inside the runtime lock or allocator. */
static __thread volatile int filc_crit;
static __thread int filc_crit_masked;
static __thread volatile sig_atomic_t filc_stw_deferred;
/* Set once a user handler for an asynchronous signal is installed. */
static volatile int filc_use_mask;
static sigset_t filc_block_mask;
static volatile int filc_ready;
static __thread int filc_is_collector;
static __thread filc_thr *filc_me;

static size_t filc_heap_bytes;
static size_t filc_gc_threshold = 256 * 1024;
static size_t filc_freed_objs;
static int filc_in_gc;

static void filc_resolve_libc(void);
static void filc_maybe_gc(void);
void filc_panic(const char *msg);

#define filc_compiler_barrier() __asm__ __volatile__("" : : : "memory")

/* tcc does not predefine __ATOMIC_SEQ_CST. A locked add is the counter
 * these paths need, and it stays correct when two threads lock at once. */
static void filc_cnt_add(int *p, int d)
{
#if defined(__x86_64__) || defined(__i386__)
    __asm__ __volatile__("lock addl %1, %0" : "+m"(*p) : "r"(d) : "memory");
#else
    __atomic_fetch_add(p, d, 5);
#endif
}

static int filc_cnt_load(int *p)
{
    int v;
#if defined(__x86_64__) || defined(__i386__)
    __asm__ __volatile__("movl %1, %0" : "=r"(v) : "m"(*p) : "memory");
#else
    v = __atomic_load_n(p, 5);
#endif
    return v;
}

/* Capability for argument idx of call frame d, or NULL when unset. */
static void *filc_call_cap(int d, int idx)
{
    if (idx >= call_n[d])
        return NULL;
    return call_caps[d][idx];
}

static void filc_snap_tls(filc_thr *t)
{
    int i, j, depth;
    depth = call_depth;
    if (depth < 0)
        depth = 0;
    if (depth > FILC_MAX_DEPTH)
        depth = FILC_MAX_DEPTH;
    t->call_depth = depth;
    t->ret_n = filc_ret_n;
    t->ret_cap = filc_ret_cap;
    for (i = 0; i < FILC_MAX_RET_CAPS; i++)
        t->ret_caps[i] = filc_ret_caps[i];
    for (i = 0; i < depth; i++)
        for (j = 0; j < FILC_MAX_PTR_ARGS; j++)
            t->caps[i][j] = j < call_n[i] ? call_caps[i][j] : NULL;
}

/* Record a stack bound inside this frame, then spin. The collector
 * scans [sp, stack_hi). Nothing above sp is written while we wait. */
static void filc_ack_spin(filc_thr *t)
{
    volatile char marker;
    sig_atomic_t gen;
    unsigned spins = 0;
    filc_snap_tls(t);
    t->nregs = 0;
    t->sp = (uintptr_t)&marker;
    filc_compiler_barrier();
    /* Acknowledge whichever collection is current. A thread that is
     * still here from the previous one must answer the next as well. */
    while ((gen = filc_stop) != 0) {
        if (t->ack != gen)
            t->ack = gen;
        if (++spins == 1024) {
            spins = 0;
            filc_syscall(24, 0, 0, 0, 0, 0, 0);
        }
        __asm__ __volatile__("pause");
    }
}

static void filc_on_stw(int sig, siginfo_t *info, void *ctx)
{
    filc_thr *t = filc_me;
    /* Park after the critical section, once the table is consistent. */
    if (filc_crit && filc_stop && !filc_is_collector) {
        filc_stw_deferred = 1;
        return;
    }
    if (!filc_stop || filc_is_collector || !t) {
        if (filc_old_stw.sa_flags & SA_SIGINFO) {
            if (filc_old_stw.sa_sigaction)
                filc_old_stw.sa_sigaction(sig, info, ctx);
        } else if (filc_old_stw.sa_handler
                   && filc_old_stw.sa_handler != SIG_DFL
                   && filc_old_stw.sa_handler != SIG_IGN) {
            filc_old_stw.sa_handler(sig);
        }
        return;
    }
#ifdef __x86_64__
    if (ctx) {
        ucontext_t *uc = (ucontext_t *)ctx;
        int i, n = NGREG;
        if (n > 32)
            n = 32;
        for (i = 0; i < n; i++)
            t->regs[i] = (uintptr_t)uc->uc_mcontext.gregs[i];
        t->nregs = n;
    }
#else
    (void)ctx;
    t->nregs = 0;
#endif
    filc_ack_spin(t);
}

/* Nostdlib stand-ins. A weak body stays a call, so filc_ptglue.o
 * (hosted) replaces every one of these with glibc. These bodies must
 * not call glibc. The lock is always recursive: filc_lock takes it
 * again while the thread already holds it. */
static int filc_host_cas(volatile int *p, int old, int newv)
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

static volatile int filc_host_next_id;
static __thread int filc_host_my_id;

/* A nonzero owner id for this thread, assigned once. Asking the kernel
 * for the thread id on every lock costs a system call. */
static int filc_host_new_id(void)
{
    int cur, id;
    for (;;) {
        cur = filc_host_next_id;
        id = cur + 1;
        if (id <= 0)
            id = 1;
        if (filc_host_cas(&filc_host_next_id, cur, id))
            break;
    }
    /* A signal handler may have assigned this thread an id meanwhile. */
    if (!filc_host_my_id)
        filc_host_my_id = id;
    return filc_host_my_id;
}

#define filc_host_tid() (filc_host_my_id ? filc_host_my_id : filc_host_new_id())

/* Layout: owner id, recursion depth, number of waiting threads. */
__attribute__((weak))
int filc_host_pthread_mutex_lock(pthread_mutex_t *m)
{
    volatile int *owner;
    int *depth;
    int *waiters;
    int tid;
    if (!m)
        return 22;
    owner = (volatile int *)m;
    depth = (int *)m + 1;
    waiters = (int *)m + 2;
    tid = filc_host_tid();
    for (;;) {
        int cur = *owner;
        if (cur == tid) {
            (*depth)++;
            return 0;
        }
        if (cur == 0) {
            if (filc_host_cas(owner, 0, tid)) {
                *depth = 1;
                return 0;
            }
            continue;
        }
        filc_cnt_add(waiters, 1);
        filc_syscall(202, (long)owner, 0, cur, 0, 0, 0);
        filc_cnt_add(waiters, -1);
    }
}

__attribute__((weak))
int filc_host_pthread_mutex_unlock(pthread_mutex_t *m)
{
    volatile int *owner;
    int *depth;
    int zero = 0;
    if (!m)
        return 22;
    owner = (volatile int *)m;
    depth = (int *)m + 1;
    if (*owner != filc_host_tid())
        return 1;
    if (*depth > 1) {
        (*depth)--;
        return 0;
    }
    *depth = 0;
    /* The exchange orders this release before the waiter check. */
    __asm__ __volatile__("xchgl %0, %1" : "+r"(zero), "+m"(*owner)
        : : "memory");
    if (*((volatile int *)m + 2))
        filc_syscall(202, (long)owner, 1, 1, 0, 0, 0);
    return 0;
}

/* Recursive owner for one FILE. block is 0 for ftrylockfile. */
int filc_io_lock(int *owner, int *depth, int block)
{
    int tid = filc_host_tid();

    for (;;) {
        int cur = *owner;

        if (cur == tid) {
            (*depth)++;
            return 0;
        }
        if (cur == 0 && filc_host_cas(owner, 0, tid)) {
            *depth = 1;
            return 0;
        }
        if (!block)
            return 16;
        filc_syscall(202, (long)owner, 0, cur, 0, 0, 0);
    }
}

void filc_io_unlock(int *owner, int *depth)
{
    if (*owner != filc_host_tid())
        return;
    if (*depth > 1) {
        (*depth)--;
        return;
    }
    *depth = 0;
    __asm__ __volatile__("" : : : "memory");
    *owner = 0;
    filc_syscall(202, (long)owner, 1, 1, 0, 0, 0);
}

__attribute__((weak))
int filc_host_pthread_mutex_init(pthread_mutex_t *m, const pthread_mutexattr_t *a)
{
    (void)a;
    if (!m)
        return 22;
    *(volatile int *)m = 0;
    *((int *)m + 1) = 0;
    *((int *)m + 2) = 0;
    return 0;
}

__attribute__((weak))
int filc_host_pthread_mutexattr_init(pthread_mutexattr_t *a)
{
    (void)a;
    return 0;
}

__attribute__((weak))
int filc_host_pthread_mutexattr_settype(pthread_mutexattr_t *a, int type)
{
    (void)a;
    (void)type;
    return 0;
}

__attribute__((weak))
int filc_host_pthread_mutexattr_destroy(pthread_mutexattr_t *a)
{
    (void)a;
    return 0;
}

__attribute__((weak))
int filc_host_pthread_once(pthread_once_t *once, void (*fn)(void))
{
    if (!once || *once)
        return 0;
    *once = 1;
    if (fn)
        fn();
    return 0;
}

__attribute__((weak))
int filc_host_pthread_sigmask(int how, const sigset_t *set, sigset_t *old)
{
    (void)how;
    (void)set;
    (void)old;
    return 0;
}

__attribute__((weak))
pthread_t filc_host_pthread_self(void)
{
    return 1;
}

__attribute__((weak))
int filc_host_pthread_getattr_np(pthread_t thread, pthread_attr_t *attr)
{
    (void)thread;
    (void)attr;
    return -1;
}

__attribute__((weak))
int filc_host_pthread_attr_getstack(const pthread_attr_t *attr,
    void **stackaddr, size_t *stacksize)
{
    (void)attr;
    (void)stackaddr;
    (void)stacksize;
    return 0;
}

__attribute__((weak))
int filc_host_pthread_attr_destroy(pthread_attr_t *attr)
{
    (void)attr;
    return 0;
}

__attribute__((weak))
int filc_host_pthread_kill(pthread_t thread, int sig)
{
    (void)thread;
    (void)sig;
    return 0;
}

__attribute__((weak))
int filc_host_pthread_exit_init(void (*fn)(void *))
{
    (void)fn;
    return -1;
}

__attribute__((weak))
int filc_host_pthread_exit_arm(void *arg)
{
    (void)arg;
    return -1;
}

#define pthread_mutex_lock filc_host_pthread_mutex_lock
#define pthread_mutex_unlock filc_host_pthread_mutex_unlock
#define pthread_mutex_init filc_host_pthread_mutex_init
#define pthread_mutexattr_init filc_host_pthread_mutexattr_init
#define pthread_mutexattr_settype filc_host_pthread_mutexattr_settype
#define pthread_mutexattr_destroy filc_host_pthread_mutexattr_destroy
#define pthread_once filc_host_pthread_once
#define pthread_sigmask filc_host_pthread_sigmask
#define pthread_self filc_host_pthread_self
#define pthread_getattr_np filc_host_pthread_getattr_np
#define pthread_attr_getstack filc_host_pthread_attr_getstack
#define pthread_attr_destroy filc_host_pthread_attr_destroy
#define pthread_kill filc_host_pthread_kill

/* Nostdlib stand-ins for the runtime's own calls. Hosted filc_ioglue.o
 * replaces each one with glibc. These bodies must not call the public
 * names. A negative result is -errno from the kernel. Mode is a real
 * argument: va_arg would call the checked helper and panic. */
__attribute__((weak))
int filc_host_open(const char *path, int flags)
{
    return (int)filc_syscall(2, (long)path, flags, 0, 0, 0, 0);
}

__attribute__((weak))
int filc_host_open_mode(const char *path, int flags, unsigned mode)
{
    return (int)filc_syscall(2, (long)path, flags, (long)mode, 0, 0, 0);
}

__attribute__((weak))
long filc_host_read(int fd, void *buf, unsigned long n)
{
    return filc_syscall(0, fd, (long)buf, (long)n, 0, 0, 0);
}

__attribute__((weak))
int filc_host_close(int fd)
{
    return (int)filc_syscall(3, fd, 0, 0, 0, 0, 0);
}

__attribute__((weak))
long filc_host_lseek(int fd, long offset, int whence)
{
    return filc_syscall(8, fd, offset, whence, 0, 0, 0);
}

#define read filc_host_read
#define close filc_host_close
#define lseek filc_host_lseek

static void filc_publish_self(void)
{
    filc_thr *t;
    pthread_attr_t attr;
    void *base = NULL;
    size_t size = 0;
    t = (filc_thr *)calloc(1, sizeof(*t));
    if (!t)
        filc_panic("out of memory");
    t->id = pthread_self();
    if (pthread_getattr_np(pthread_self(), &attr) == 0) {
        pthread_attr_getstack(&attr, &base, &size);
        pthread_attr_destroy(&attr);
        t->stack_lo = base;
        t->stack_hi = (char *)base + size;
        t->pid = (int)filc_syscall(39, 0, 0, 0, 0, 0, 0);
        t->tid = (int)filc_syscall(186, 0, 0, 0, 0, 0, 0);
        /* A later destructor of the program can publish this thread
         * again. Arming again lets the hook run once more. */
        filc_host_pthread_exit_arm(t);
    }
    /* Publish under filc_thr_mu so two threads cannot drop a list node.
     * filc_entering stays nonzero across this, and stop-the-world will
     * not walk the list until that count returns to zero. */
    pthread_mutex_lock(&filc_thr_mu);
    t->next = filc_threads;
    filc_threads = t;
    filc_cnt_add(&filc_nthreads, 1);
    filc_cnt_add(&filc_thr_seq, 1);
    pthread_mutex_unlock(&filc_thr_mu);
    filc_me = t;
}

/* Bit operations the lock uses before a capability frame exists.
 * The public functions check the 128-byte set, then call these. */
void filc_sig_empty(void *set)
{
    unsigned char *b = set;
    int i;

    for (i = 0; i < 128; i++)
        b[i] = 0;
}

void filc_sig_fill(void *set)
{
    unsigned char *b = set;
    int i;

    for (i = 0; i < 8; i++)
        b[i] = 255;
    for (i = 8; i < 128; i++)
        b[i] = 0;
}

void filc_sig_del(void *set, int sig)
{
    unsigned char *b = set;

    if (sig <= 0 || sig > 64)
        return;
    b[(sig - 1) / 8] &= (unsigned char)~(1u << ((sig - 1) % 8));
}

/* The public struct is 152 bytes: handler, 128-byte mask, flags, restorer.
 * rt_sigaction wants 32 bytes in a different order. This runs from the
 * lock init, which has no capability frame. SA_RESTORER is 0x04000000
 * and is not declared by the header. */
extern void filc_sig_restore(void);

typedef char filc_sa_size_ok[(sizeof(struct sigaction) == 152
    && offsetof(struct sigaction, sa_flags) == 136
    && offsetof(struct sigaction, sa_restorer) == 144) ? 1 : -1];

static void filc_note_handler(int sig, unsigned long handler);
static void filc_thread_exit(void *arg);

int filc_sig_action(int sig, const void *act, void *old)
{
    struct {
        unsigned long handler;
        unsigned long flags;
        unsigned long restorer;
        unsigned long mask;
    } ka, ko;
    const unsigned char *u;
    unsigned char *o;
    long r;
    int i;

    if (act) {
        u = act;
        ka.handler = 0;
        ka.mask = 0;
        ka.restorer = 0;
        ka.flags = 0;
        for (i = 0; i < 8; i++) {
            ka.handler |= (unsigned long)u[i] << (8 * i);
            ka.mask |= (unsigned long)u[8 + i] << (8 * i);
            ka.restorer |= (unsigned long)u[144 + i] << (8 * i);
        }
        for (i = 0; i < 4; i++)
            ka.flags |= (unsigned long)u[136 + i] << (8 * i);
        if (filc_ready)
            filc_note_handler(sig, ka.handler);
        if ((ka.flags & 0x04000000ul) == 0) {
            ka.flags |= 0x04000000ul;
            ka.restorer = (unsigned long)filc_sig_restore;
        }
    }
    r = filc_syscall(13, sig, act ? (long)&ka : 0, old ? (long)&ko : 0,
        8, 0, 0);
    if (r < 0) {
        *__errno_location() = (int)-r;
        return -1;
    }
    if (old) {
        o = old;
        for (i = 0; i < 152; i++)
            o[i] = 0;
        for (i = 0; i < 8; i++) {
            o[i] = (unsigned char)(ko.handler >> (8 * i));
            o[8 + i] = (unsigned char)(ko.mask >> (8 * i));
            o[144 + i] = (unsigned char)(ko.restorer >> (8 * i));
        }
        for (i = 0; i < 4; i++)
            o[136 + i] = (unsigned char)(ko.flags >> (8 * i));
    }
    return 0;
}

/* Fault signals were never blocked by the lock. */
static int filc_sig_sync(int sig)
{
    return sig == SIGSEGV || sig == SIGBUS || sig == SIGFPE
        || sig == SIGILL || sig == SIGABRT;
}

static int filc_handler_async(int sig, unsigned long handler)
{
    if (handler == (unsigned long)SIG_DFL || handler == (unsigned long)SIG_IGN)
        return 0;
    /* SIG_ERR and SIG_HOLD are not handlers. */
    if (handler == (unsigned long)-1 || handler == 2)
        return 0;
    if (handler == (unsigned long)filc_on_stw)
        return 0;
    return !filc_sig_sync(sig);
}

static void filc_init_lock(void)
{
    pthread_mutexattr_t a;
    struct sigaction sa;
    int sig;
    pthread_mutexattr_init(&a);
    pthread_mutexattr_settype(&a, PTHREAD_MUTEX_RECURSIVE);
    pthread_mutex_init(&filc_mu, &a);
    pthread_mutex_init(&filc_thr_mu, &a);
    pthread_mutexattr_destroy(&a);
    filc_sig_fill(&filc_block_mask);
    filc_sig_del(&filc_block_mask, SIGSEGV);
    filc_sig_del(&filc_block_mask, SIGBUS);
    filc_sig_del(&filc_block_mask, SIGFPE);
    filc_sig_del(&filc_block_mask, SIGILL);
    filc_sig_del(&filc_block_mask, SIGABRT);
    memset(&sa, 0, sizeof sa);
    sa.sa_sigaction = filc_on_stw;
    filc_sig_empty(&sa.sa_mask);
    sa.sa_flags = SA_SIGINFO | SA_RESTART;
    if (filc_sig_action(FILC_STW_SIG, &sa, &filc_old_stw) == 0)
        filc_stw_ok = 1;
    /* Handlers installed before the runtime started. */
    for (sig = 1; sig <= 64; sig++) {
        unsigned long ko[4];
        unsigned long h;
        /* 32 and 33 belong to the host thread library. */
        if (filc_sig_sync(sig) || sig == 32 || sig == 33)
            continue;
        if (sig == FILC_STW_SIG && filc_stw_ok)
            h = (unsigned long)filc_old_stw.sa_handler;
        else if (filc_syscall(13, sig, 0, (long)ko, 8, 0, 0) < 0)
            continue;
        else
            h = ko[0];
        if (filc_handler_async(sig, h)) {
            filc_use_mask = 1;
            break;
        }
    }
    filc_host_pthread_exit_init(filc_thread_exit);
    filc_resolve_libc();
    filc_compiler_barrier();
    filc_ready = 1;
}

#define filc_init_once() do { \
        if (!filc_ready) \
            pthread_once(&filc_once, filc_init_lock); \
    } while (0)

static void filc_crit_mask(void)
{
    pthread_sigmask(SIG_BLOCK, &filc_block_mask, &filc_saved_mask);
    filc_crit_masked = 1;
}

/* Enter a region the stop-the-world handler must not interrupt. With
 * no user handlers this is a flag. Once one is installed, asynchronous
 * signals are blocked as well, so a handler cannot re-enter. */
#define filc_crit_begin() do { \
        filc_init_once(); \
        filc_crit = 1; \
        filc_compiler_barrier(); \
        if (filc_use_mask) \
            filc_crit_mask(); \
    } while (0)

static void filc_crit_finish(void)
{
    if (filc_crit_masked) {
        filc_crit_masked = 0;
        pthread_sigmask(SIG_SETMASK, &filc_saved_mask, NULL);
    }
    filc_compiler_barrier();
    filc_crit = 0;
    filc_compiler_barrier();
    if (filc_stw_deferred) {
        filc_stw_deferred = 0;
        if (filc_stop && !filc_is_collector && filc_me)
            filc_ack_spin(filc_me);
    }
}

#define filc_crit_end() do { \
        filc_compiler_barrier(); \
        if (filc_crit_masked || filc_stw_deferred) { \
            filc_crit_finish(); \
        } else { \
            filc_crit = 0; \
            filc_compiler_barrier(); \
            if (filc_stw_deferred) \
                filc_crit_finish(); \
        } \
    } while (0)

/* After taking a lock, adopt masking if it was switched on meanwhile. */
#define filc_crit_recheck() do { \
        if (filc_use_mask && !filc_crit_masked) \
            filc_crit_mask(); \
    } while (0)

static void filc_raw_acquire(void)
{
    int v;
    if (filc_crit)
        filc_crit++;
    else
        filc_crit_begin();
    for (;;) {
        v = 1;
        __asm__ __volatile__("xchgl %0, %1" : "+r"(v), "+m"(filc_raw_busy)
            : : "memory");
        if (!v)
            break;
        while (*(volatile int *)&filc_raw_busy)
            __asm__ __volatile__("pause");
    }
    filc_crit_recheck();
}

static void filc_raw_release(void)
{
    filc_compiler_barrier();
    *(volatile int *)&filc_raw_busy = 0;
    if (filc_crit > 1)
        filc_crit--;
    else
        filc_crit_end();
}

static void filc_lock(void)
{
    if (filc_lock_depth > 0) {
        pthread_mutex_lock(&filc_mu);
        filc_lock_depth++;
        return;
    }
    filc_crit_begin();
    if (!filc_me) {
        filc_cnt_add(&filc_entering, 1);
        filc_publish_self();
        filc_cnt_add(&filc_entering, -1);
    }
    for (;;) {
        if (filc_stop && !filc_is_collector) {
            filc_stw_deferred = 0;
            filc_ack_spin(filc_me);
            continue;
        }
        pthread_mutex_lock(&filc_mu);
        if (filc_stop && !filc_is_collector) {
            pthread_mutex_unlock(&filc_mu);
            continue;
        }
        break;
    }
    filc_crit_recheck();
    filc_lock_depth = 1;
}

static void filc_unlock(void)
{
    if (filc_lock_depth <= 0)
        return;
    filc_lock_depth--;
    pthread_mutex_unlock(&filc_mu);
    if (filc_lock_depth == 0)
        filc_crit_end();
}

/* Taking both locks after raising the flag waits out any thread still
 * in an unmasked section. */
static void filc_enable_mask(void)
{
    filc_init_once();
    filc_use_mask = 1;
    filc_compiler_barrier();
    filc_lock();
    filc_raw_acquire();
    filc_raw_release();
    filc_unlock();
}

/* Called before a user handler is installed. */
static void filc_note_handler(int sig, unsigned long handler)
{
    if (filc_handler_async(sig, handler))
        filc_enable_mask();
}

void filc_note_signal(int sig, void *handler)
{
    filc_note_handler(sig, (unsigned long)handler);
}

/* Nonzero once the lock blocks asynchronous signals. */
int filc_lock_masking(void)
{
    filc_init_once();
    return filc_use_mask;
}

static void filc_err_write(const char *s, unsigned long n)
{
    if (s && n)
        filc_syscall(1, 2, (long)s, (long)n, 0, 0, 0);
}

static void filc_err_str(const char *s)
{
    unsigned long n = 0;
    if (!s)
        s = "(null)";
    while (s[n])
        n++;
    filc_err_write(s, n);
}

static void filc_err_hex(unsigned long v)
{
    char buf[18];
    int i;
    buf[0] = '0';
    buf[1] = 'x';
    for (i = 0; i < 16; i++)
        buf[2 + i] = "0123456789abcdef"[(v >> ((15 - i) * 4)) & 0xf];
    filc_err_write(buf, 18);
}

static void filc_err_dec(unsigned long v)
{
    char buf[32];
    int i = 32;
    if (!v) {
        filc_err_write("0", 1);
        return;
    }
    while (v) {
        buf[--i] = (char)('0' + (v % 10));
        v /= 10;
    }
    filc_err_write(buf + i, (unsigned long)(32 - i));
}

void filc_panic(const char *msg)
{
    filc_err_str("filc: ");
    filc_err_str(msg ? msg : "panic");
    filc_err_str("\n");
    abort();
}

/* Direct calls to these libc entries are not wrapped. Panic here, before
 * glibc reads a caller pointer. Threads stay callable: stop-the-world
 * uses them, and tests/filc/gc_pause.c and gc_mt.c do too. */
void filc_unchecked(const char *name)
{
    filc_err_str("filc: unchecked ");
    filc_err_str(name ? name : "libc");
    filc_err_str("\n");
    abort();
}

static unsigned filc_hash(void *p)
{
    uintptr_t x = (uintptr_t)p >> 3;
    x *= (uintptr_t)0x9E3779B97F4A7C15ull;
    return (unsigned)(x >> 32) & (filc_nbuckets - 1);
}

static filc_object *filc_lookup(void *payload)
{
    filc_object *o;
    for (o = buckets[filc_hash(payload)]; o; o = o->next)
        if (o->payload == payload)
            return o;
    return NULL;
}

/* Double the table. On failure the old table stays in use. */
static void filc_grow_table(void)
{
    unsigned n = filc_nbuckets * 2;
    unsigned b, h;
    filc_object **old = buckets;
    filc_object **nt;
    filc_object *o, *next;
    if (n <= filc_nbuckets || n > (1u << 30))
        return;
    nt = (filc_object **)calloc(n, sizeof(*nt));
    if (!nt)
        return;
    buckets = nt;
    filc_nbuckets = n;
    for (b = 0; b < n / 2; b++) {
        for (o = old[b]; o; o = next) {
            next = o->next;
            h = filc_hash(o->payload);
            o->next = nt[h];
            nt[h] = o;
        }
    }
    if (old != filc_buckets0)
        free(old);
}

static void filc_insert(filc_object *o)
{
    unsigned h;
    if (++filc_nobjs > filc_nbuckets)
        filc_grow_table();
    h = filc_hash(o->payload);
    o->next = buckets[h];
    buckets[h] = o;
}

static filc_object *filc_need(void *lower, const char *what)
{
    filc_object *o;
    if (!lower)
        filc_panic("null capability");
    o = filc_lookup(lower);
    if (!o || o->payload != lower)
        filc_panic(what ? what : "bad capability");
    if (o->flags & FILC_FREE)
        filc_panic("use after free");
    return o;
}

static size_t filc_naux(filc_object *o)
{
    if (!o->size)
        return 0;
    return (o->size + sizeof(void *) - 1) / sizeof(void *);
}

static uintptr_t *filc_ensure_aux(filc_object *o)
{
    size_t n;
    if (o->aux)
        return o->aux;
    n = filc_naux(o);
    if (!n)
        filc_panic("unaligned pointer");
    o->aux = (uintptr_t *)calloc(n, sizeof(uintptr_t));
    if (!o->aux)
        filc_panic("out of memory");
    return o->aux;
}

static void filc_apply_inits(void);

static size_t filc_aux_index(filc_object *o, void *addr)
{
    uintptr_t a = (uintptr_t)addr;
    uintptr_t lo = (uintptr_t)o->payload;
    size_t idx;
    if (a & (sizeof(void *) - 1))
        filc_panic("unaligned pointer");
    if (a < lo)
        filc_panic("out of bounds");
    idx = (size_t)((a - lo) / sizeof(void *));
    if (idx >= filc_naux(o))
        filc_panic("out of bounds");
    return idx;
}

/* lower == payload. Idempotent. Stack and global objects are side
 * allocations registered in the table; heap objects are registered
 * by filc_malloc with the header immediately below the payload.
 * A second cover may set READONLY and may grow size. It does not
 * shrink, and it does not touch FREE or FUNC objects. */
void *filc_cover(void *payload, size_t size, unsigned flags)
{
    filc_object *o;
    if (!filc_inits_done)
        filc_apply_inits();
    if (!payload)
        return NULL;
    filc_lock();
    o = filc_lookup(payload);
    if (o) {
        if (!(o->flags & (FILC_FREE | FILC_FUNC)) && size > o->size) {
            if (o->aux) {
                size_t old_n = filc_naux(o);
                size_t new_n;
                uintptr_t *naux;
                o->size = size;
                new_n = filc_naux(o);
                if (new_n > old_n) {
                    naux = (uintptr_t *)realloc(o->aux, new_n * sizeof(uintptr_t));
                    if (!naux) {
                        filc_unlock();
                        filc_panic("out of memory");
                    }
                    memset(naux + old_n, 0, (new_n - old_n) * sizeof(uintptr_t));
                    o->aux = naux;
                }
            } else {
                o->size = size;
            }
        }
        if ((flags & FILC_READONLY) && !(o->flags & FILC_FREE))
            o->flags |= FILC_READONLY;
        filc_unlock();
        return o->payload;
    }
    o = (filc_object *)calloc(1, sizeof(*o));
    if (!o) {
        filc_unlock();
        filc_panic("out of memory");
    }
    o->magic = FILC_MAGIC;
    o->flags = flags & ~FILC_FREE;
    o->size = size;
    o->payload = payload;
    filc_insert(o);
    filc_unlock();
    return payload;
}

void filc_uncover(void *lower)
{
    filc_object *o, **pp;
    if (!lower)
        return;
    filc_lock();
    pp = &buckets[filc_hash(lower)];
    for (; (o = *pp); pp = &o->next) {
        if (o->payload != lower)
            continue;
        if (o->flags & FILC_HEAP)
            break;
        *pp = o->next;
        filc_nobjs--;
        free(o->aux);
        free(o);
        break;
    }
    filc_unlock();
}

void filc_check(void *lower, void *ptr, size_t size, int write)
{
    filc_object *o;
    uintptr_t p, lo, hi;
    /* Globals are registered by init records. A check can run before
     * the constructor if another constructor touches one. */
    if (!filc_inits_done)
        filc_apply_inits();
    filc_lock();
    o = filc_need(lower, "bad capability");
    if (write && (o->flags & FILC_READONLY)) {
        filc_unlock();
        filc_panic("write to read-only");
    }
    p = (uintptr_t)ptr;
    lo = (uintptr_t)o->payload;
    hi = lo + o->size;
    if (!ptr && size) {
        filc_unlock();
        filc_panic("null capability");
    }
    if (p < lo || p > hi || size > (size_t)(hi - p)) {
        void *ret = __builtin_return_address(0);
        filc_unlock();
        filc_err_str("filc: out of bounds ptr=");
        filc_err_hex((unsigned long)ptr);
        filc_err_str(" lower=");
        filc_err_hex(lo);
        filc_err_str(" upper=");
        filc_err_hex(hi);
        filc_err_str(" size=");
        filc_err_dec(size);
        filc_err_str(" ret=");
        filc_err_hex((unsigned long)ret);
        filc_err_str("\n");
        abort();
    }
    filc_unlock();
}

void filc_check_func(void *lower, void *ptr)
{
    filc_object *o;
    if (!filc_inits_done)
        filc_apply_inits();
    filc_lock();
    o = filc_need(lower, "bad capability");
    if (!(o->flags & FILC_FUNC) || ptr != o->payload) {
        filc_unlock();
        filc_panic("not a function");
    }
    filc_unlock();
}

void *filc_load_cap(void *lower, void *addr)
{
    filc_object *o;
    uintptr_t cap = 0;
    size_t idx;
    if (!filc_inits_done)
        filc_apply_inits();
    filc_lock();
    o = filc_need(lower, "bad capability");
    idx = filc_aux_index(o, addr);
    if (o->aux)
        cap = o->aux[idx];
    filc_unlock();
    return (void *)cap;
}

/* Check a pointer slot and return its capability in one call. The
 * compiler uses this when the load was not proven in bounds. */
void *filc_load_ptr(void *lower, void *addr)
{
    filc_object *o;
    uintptr_t cap = 0, p, lo, hi;
    size_t idx;
    if (!filc_inits_done)
        filc_apply_inits();
    filc_lock();
    o = filc_need(lower, "bad capability");
    p = (uintptr_t)addr;
    lo = (uintptr_t)o->payload;
    hi = lo + o->size;
    if (!addr) {
        filc_unlock();
        filc_panic("null capability");
    }
    if (p < lo || p > hi || sizeof(void *) > (size_t)(hi - p)) {
        filc_unlock();
        filc_panic("out of bounds");
    }
    idx = filc_aux_index(o, addr);
    if (o->aux)
        cap = o->aux[idx];
    filc_unlock();
    return (void *)cap;
}

void filc_store_cap(void *lower, void *addr, void *val_lower)
{
    filc_object *o;
    size_t idx;
    if (!filc_inits_done)
        filc_apply_inits();
    filc_lock();
    o = filc_need(lower, "bad capability");
    if (o->flags & FILC_READONLY) {
        filc_unlock();
        filc_panic("write to read-only");
    }
    idx = filc_aux_index(o, addr);
    if (val_lower || o->aux) {
        uintptr_t *aux = filc_ensure_aux(o);
        aux[idx] = (uintptr_t)val_lower;
    }
    filc_unlock();
}

/* One pointer initializer, or (slot == NULL) a global object's size.
 * The compiler writes this into the filc_init section. Pointers are
 * relocated; the two sizes are absolute. Keep this layout in sync with
 * FILC_INIT_REC_SIZE in tccgen.c. */
typedef struct filc_init_rec {
    void *slot;
    void *obj;
    void *tgt;
    uint64_t obj_size;
    uint64_t tgt_size;
    uint32_t obj_flags;
    uint32_t tgt_flags;
} filc_init_rec;

typedef char filc_init_rec_size_ok[(sizeof(filc_init_rec) == 48) ? 1 : -1];

extern filc_init_rec __start_filc_init[] __attribute__((weak));
extern filc_init_rec __stop_filc_init[] __attribute__((weak));

static int filc_inits_running;

static void filc_apply_inits(void)
{
    filc_init_rec *p, *end;
    if (filc_inits_done || filc_inits_running)
        return;
    filc_inits_running = 1;
    p = __start_filc_init;
    end = __stop_filc_init;
    if (p && end && p < end) {
        /* Every slot is stored before any object is frozen. A const
         * aggregate has one record per pointer; freezing after the
         * first store made the rest panic. */
        for (; p + 1 <= end; p++) {
            if (!p->obj)
                continue;
            if (!p->slot) {
                filc_cover(p->obj, (size_t)p->obj_size,
                    p->obj_flags & ~FILC_READONLY);
                continue;
            }
            filc_cover(p->obj, (size_t)p->obj_size,
                p->obj_flags & ~FILC_READONLY);
            if (p->tgt)
                filc_cover(p->tgt, (size_t)p->tgt_size,
                    p->tgt_flags & ~FILC_READONLY);
            filc_store_cap(p->obj, p->slot, p->tgt);
        }
        for (p = __start_filc_init; p + 1 <= end; p++) {
            if (!p->obj)
                continue;
            if (p->obj_flags & FILC_READONLY)
                filc_cover(p->obj, (size_t)p->obj_size, FILC_READONLY);
            if (p->slot && p->tgt && (p->tgt_flags & FILC_READONLY))
                filc_cover(p->tgt, (size_t)p->tgt_size, FILC_READONLY);
        }
    }
    filc_inits_done = 1;
    filc_inits_running = 0;
}

__attribute__((constructor)) static void filc_init_globals(void)
{
    filc_apply_inits();
}

static void *filc_alloc_heap_at(size_t size, size_t align, int zero)
{
    size_t hdr, pad, total;
    char *block;
    filc_object *o;
    void *payload;
    uintptr_t raw, aligned;
    hdr = (sizeof(filc_object) + 15) & ~(size_t)15;
    if (align < 16)
        align = 16;
    /* block and hdr are 16-aligned, so the payload needs at most
     * align-16 bytes of padding to land on align. */
    pad = align - 16;
    if (pad > (size_t)-1 - hdr || size > (size_t)-1 - hdr - pad) {
        filc_ret_cap = NULL;
        return NULL;
    }
    total = hdr + pad + size;
    block = zero ? (char *)calloc(1, total) : (char *)malloc(total);
    if (!block) {
        filc_ret_cap = NULL;
        return NULL;
    }
    raw = (uintptr_t)(block + hdr);
    aligned = (raw + align - 1) & ~(align - 1);
    payload = (void *)aligned;
    o = (filc_object *)block;
    o->magic = FILC_MAGIC;
    o->flags = FILC_HEAP;
    o->size = size;
    o->aux = NULL;
    o->payload = payload;
    o->next = NULL;
    o->alloc_size = size;
    o->mark = 0;
    filc_lock();
    filc_heap_bytes += size;
    filc_insert(o);
    filc_unlock();
    /* The pointer is the lower. A -nostdlib caller learns that through
     * filc_get_ret. Hosted malloc still uses the pointer bits directly. */
    filc_ret_cap = payload;
    return payload;
}

static void *filc_alloc_heap(size_t size, int zero)
{
    return filc_alloc_heap_at(size, 16, zero);
}

void *filc_aligned_alloc(size_t align, size_t size)
{
    if (!align || (align & (align - 1)) || size % align) {
        filc_ret_cap = NULL;
        return NULL;
    }
    filc_maybe_gc();
    return filc_alloc_heap_at(size, align, 0);
}

/* Exact size. Alignment is raised to 16 by the heap. posix_memalign
 * may ask for a size that is not a multiple of the alignment. */
void *filc_memalign(size_t align, size_t size)
{
    filc_maybe_gc();
    return filc_alloc_heap_at(size, align, 0);
}

void *filc_malloc(size_t size)
{
    filc_maybe_gc();
    return filc_alloc_heap(size, 0);
}

/* C args are n, a, b, c, d, e, f. The kernel wants n in %rax, then
 * %rdi, %rsi, %rdx, %r10, %r8, %r9. The 7th C argument is at 8(%rsp). */
long filc_syscall(long n, long a, long b, long c, long d, long e, long f);
asm(
    ".text\n"
    ".globl filc_syscall\n"
    "filc_syscall:\n"
    "mov %rdi, %rax\n"
    "mov %rsi, %rdi\n"
    "mov %rdx, %rsi\n"
    "mov %rcx, %rdx\n"
    "mov %r8, %r10\n"
    "mov %r9, %r8\n"
    "mov 8(%rsp), %r9\n"
    "syscall\n"
    "ret\n"
);

void *filc_calloc(size_t nmemb, size_t size)
{
    if (nmemb && size > (size_t)-1 / nmemb) {
        filc_ret_cap = NULL;
        return NULL;
    }
    filc_maybe_gc();
    return filc_alloc_heap(nmemb * size, 1);
}

void filc_free(void *lower, void *ptr)
{
    filc_object *o;
    if (!ptr)
        return;
    filc_lock();
    if (!lower) {
        filc_unlock();
        filc_panic("null capability");
    }
    o = filc_lookup(lower);
    if (!o) {
        filc_unlock();
        filc_panic("bad capability");
    }
    if (ptr != o->payload) {
        filc_unlock();
        filc_panic("free of interior pointer");
    }
    if (o->flags & FILC_FREE) {
        filc_unlock();
        filc_panic("double free");
    }
    if (!(o->flags & FILC_HEAP)) {
        filc_unlock();
        filc_panic("free of non-heap");
    }
    /* Quarantine: the header and payload are never reused or unmapped. */
    o->flags |= FILC_FREE;
    o->size = 0;
    filc_unlock();
}

/* Hosted builds replace this with glibc free in filc_ioglue.o. */
__attribute__((weak))
void filc_host_free(void *p)
{
    (void)p;
}

/* Release a buffer that a libc call allocated. A -filc libc returns a
 * filc heap object; host libc returns its own. Neither is a raw block. */
static void filc_libc_free(void *p)
{
    filc_object *o;
    int ours;
    if (!p)
        return;
    filc_lock();
    o = filc_lookup(p);
    ours = o && (o->flags & FILC_HEAP);
    filc_unlock();
    if (ours)
        filc_free(p, p);
    else
        filc_host_free(p);
}

void *filc_realloc(void *lower, void *ptr, size_t size)
{
    filc_object *o;
    void *np;
    size_t old, ncopy, i, na, nb;
    if (!ptr)
        return filc_malloc(size);
    filc_lock();
    o = filc_need(lower, "bad capability");
    if (ptr != o->payload) {
        filc_unlock();
        filc_panic("free of interior pointer");
    }
    if (!(o->flags & FILC_HEAP)) {
        filc_unlock();
        filc_panic("free of non-heap");
    }
    old = o->size;
    filc_unlock();
    np = filc_malloc(size);
    if (!np)
        return NULL;
    ncopy = old < size ? old : size;
    memmove(np, ptr, ncopy);
    filc_lock();
    o = filc_lookup(ptr);
    if (o && o->aux) {
        filc_object *no = filc_lookup(np);
        na = (ncopy + sizeof(void *) - 1) / sizeof(void *);
        nb = no ? filc_naux(no) : 0;
        if (na > nb)
            na = nb;
        if (no && na) {
            uintptr_t *aux = filc_ensure_aux(no);
            for (i = 0; i < na; i++)
                aux[i] = o->aux[i];
        }
    }
    if (o && (o->flags & FILC_HEAP) && !(o->flags & FILC_FREE)) {
        o->flags |= FILC_FREE;
        o->size = 0;
    }
    filc_unlock();
    return np;
}

