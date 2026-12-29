/* Included by filc_rt.c. Conservative heap GC and the register spill
 * used at a safepoint. */

/* ---- conservative heap GC ------------------------------------------- */

static uint32_t filc_epoch = 1;
static filc_object **filc_sorted;
static int filc_nsorted;
static filc_object **filc_work;
static int filc_work_n, filc_work_cap;

static int filc_obj_cmp(const void *a, const void *b)
{
    uintptr_t pa = (uintptr_t)(*(filc_object *const *)a)->payload;
    uintptr_t pb = (uintptr_t)(*(filc_object *const *)b)->payload;
    if (pa < pb)
        return -1;
    if (pa > pb)
        return 1;
    return 0;
}

/* The GC array is raw malloc memory. A checked qsort would abort. */
static void filc_sort_sift(filc_object **a, int n, int i)
{
    for (;;) {
        int l = i * 2 + 1;
        int r = l + 1;
        int m = i;
        filc_object *t;

        if (l < n && filc_obj_cmp(&a[l], &a[m]) > 0)
            m = l;
        if (r < n && filc_obj_cmp(&a[r], &a[m]) > 0)
            m = r;
        if (m == i)
            break;
        t = a[i];
        a[i] = a[m];
        a[m] = t;
        i = m;
    }
}

static void filc_sort_objs(filc_object **a, int n)
{
    int i;
    filc_object *t;

    if (n < 2)
        return;
    for (i = n / 2 - 1; i >= 0; i--)
        filc_sort_sift(a, n, i);
    for (i = n - 1; i > 0; i--) {
        t = a[0];
        a[0] = a[i];
        a[i] = t;
        filc_sort_sift(a, i, 0);
    }
}

static void filc_build_sorted(void)
{
    int b, n = 0;
    filc_object *o;
    for (b = 0; (unsigned)b < filc_nbuckets; b++)
        for (o = buckets[b]; o; o = o->next)
            n++;
    free(filc_sorted);
    filc_sorted = NULL;
    filc_nsorted = 0;
    if (!n)
        return;
    filc_sorted = (filc_object **)malloc((size_t)n * sizeof(filc_object *));
    if (!filc_sorted)
        filc_panic("out of memory");
    for (b = 0; (unsigned)b < filc_nbuckets; b++)
        for (o = buckets[b]; o; o = o->next)
            filc_sorted[filc_nsorted++] = o;
    filc_sort_objs(filc_sorted, filc_nsorted);
}

static void filc_mark_push(filc_object *o)
{
    if (!o || o->mark == filc_epoch)
        return;
    o->mark = filc_epoch;
    if (filc_work_n >= filc_work_cap) {
        int nc = filc_work_cap ? filc_work_cap * 2 : 64;
        filc_object **p = (filc_object **)realloc(filc_work,
                                                  (size_t)nc * sizeof(filc_object *));
        if (!p)
            filc_panic("out of memory");
        filc_work = p;
        filc_work_cap = nc;
    }
    filc_work[filc_work_n++] = o;
}

static void filc_mark_word(uintptr_t w);

static void filc_trace(filc_object *o)
{
    size_t i, n;
    if (!o->aux || (o->flags & FILC_FREE))
        return;
    n = filc_naux(o);
    for (i = 0; i < n; i++) {
        if (o->aux[i])
            filc_mark_word(o->aux[i]);
    }
}

static void filc_mark_drain(void)
{
    while (filc_work_n > 0)
        filc_trace(filc_work[--filc_work_n]);
}

static void filc_mark_word(uintptr_t w)
{
    filc_object *o;
    int lo, hi;
    if (!w)
        return;
    o = filc_lookup((void *)w);
    if (o) {
        filc_mark_push(o);
        return;
    }
    if (!filc_sorted || filc_nsorted <= 0)
        return;
    lo = 0;
    hi = filc_nsorted;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        uintptr_t p = (uintptr_t)filc_sorted[mid]->payload;
        if (p <= w)
            lo = mid + 1;
        else
            hi = mid;
    }
    if (lo == 0)
        return;
    o = filc_sorted[lo - 1];
    if ((uintptr_t)o->payload <= w
        && w < (uintptr_t)o->payload + o->size)
        filc_mark_push(o);
}

static void filc_scan_range(void *lo, void *hi)
{
    uintptr_t *p, *end;
    uintptr_t a, b;
    if (!lo || !hi)
        return;
    a = (uintptr_t)lo;
    b = (uintptr_t)hi;
    if (a >= b)
        return;
    a = (a + sizeof(void *) - 1) & ~(uintptr_t)(sizeof(void *) - 1);
    b &= ~(uintptr_t)(sizeof(void *) - 1);
    p = (uintptr_t *)a;
    end = (uintptr_t *)b;
    for (; p < end; p++)
        filc_mark_word(*p);
}

static void filc_mark_nonheap(void)
{
    int b;
    filc_object *o;
    for (b = 0; (unsigned)b < filc_nbuckets; b++)
        for (o = buckets[b]; o; o = o->next)
            if (!(o->flags & FILC_HEAP))
                filc_mark_push(o);
}

static void filc_mark_live_tls(void)
{
    int i, j, depth;
    depth = call_depth;
    if (depth < 0)
        depth = 0;
    if (depth > FILC_MAX_DEPTH)
        depth = FILC_MAX_DEPTH;
    for (i = 0; i < depth; i++)
        for (j = 0; j < call_n[i]; j++)
            if (call_caps[i][j])
                filc_mark_word((uintptr_t)call_caps[i][j]);
    if (filc_ret_cap)
        filc_mark_word((uintptr_t)filc_ret_cap);
    for (i = 0; i < filc_ret_n && i < FILC_MAX_RET_CAPS; i++)
        if (filc_ret_caps[i])
            filc_mark_word((uintptr_t)filc_ret_caps[i]);
}

static void filc_mark_snapshot(filc_thr *t)
{
    int i, j, depth, nregs;
    uintptr_t sp;
    depth = t->call_depth;
    if (depth < 0)
        depth = 0;
    if (depth > FILC_MAX_DEPTH)
        depth = FILC_MAX_DEPTH;
    for (i = 0; i < depth; i++)
        for (j = 0; j < FILC_MAX_PTR_ARGS; j++)
            if (t->caps[i][j])
                filc_mark_word((uintptr_t)t->caps[i][j]);
    if (t->ret_cap)
        filc_mark_word((uintptr_t)t->ret_cap);
    for (i = 0; i < t->ret_n && i < FILC_MAX_RET_CAPS; i++)
        if (t->ret_caps[i])
            filc_mark_word((uintptr_t)t->ret_caps[i]);
    nregs = t->nregs;
    if (nregs < 0)
        nregs = 0;
    if (nregs > 32)
        nregs = 32;
    for (i = 0; i < nregs; i++)
        filc_mark_word(t->regs[i]);
    sp = t->sp;
    if (t->stack_lo && t->stack_hi && (void *)sp >= t->stack_lo
        && (void *)sp < t->stack_hi)
        filc_scan_range((void *)sp, t->stack_hi);
}

void filc_spill_regs(unsigned long *regs);

static void filc_scan_self(void)
{
    unsigned long regs[6];
    volatile char marker;
    if (!filc_me || !filc_me->stack_hi)
        return;
    /* A checked setjmp aborts: this buffer has no capability. */
    filc_spill_regs(regs);
    filc_scan_range((void *)&marker, filc_me->stack_hi);
    filc_scan_range(regs, (char *)regs + sizeof regs);
}

static void filc_bump_epoch(void)
{
    int b;
    filc_object *o;
    filc_epoch++;
    if (filc_epoch != 0)
        return;
    filc_epoch = 1;
    for (b = 0; (unsigned)b < filc_nbuckets; b++)
        for (o = buckets[b]; o; o = o->next)
            o->mark = 0;
}

static void filc_sweep(void)
{
    int b;
    for (b = 0; (unsigned)b < filc_nbuckets; b++) {
        filc_object **pp = &buckets[b];
        filc_object *o;
        while ((o = *pp) != NULL) {
            if ((o->flags & FILC_HEAP) && o->mark != filc_epoch) {
                *pp = o->next;
                filc_nobjs--;
                if (filc_heap_bytes >= o->alloc_size)
                    filc_heap_bytes -= o->alloc_size;
                else
                    filc_heap_bytes = 0;
                filc_freed_objs++;
                free(o->aux);
                free(o);
            } else {
                pp = &o->next;
            }
        }
    }
}

static int filc_stacks_known(void)
{
    filc_thr *t;
    if (!filc_me || !filc_me->stack_hi)
        return 0;
    for (t = filc_threads; t; t = t->next)
        if (!t->stack_hi)
            return 0;
    return 1;
}

static void filc_mark_stdio_pins(void)
{
    int i;
    for (i = 0; i < filc_stdio_npins; i++)
        filc_mark_push(filc_stdio_pins[i].obj);
}

static void filc_gc_finish_roots(int all_threads)
{
    filc_thr *t;
    filc_build_sorted();
    filc_bump_epoch();
    filc_work_n = 0;
    filc_mark_nonheap();
    filc_mark_live_tls();
    filc_mark_stdio_pins();
    filc_scan_self();
    if (all_threads) {
        for (t = filc_threads; t; t = t->next)
            if (t != filc_me)
                filc_mark_snapshot(t);
    }
    filc_mark_drain();
    filc_sweep();
    free(filc_sorted);
    filc_sorted = NULL;
    filc_nsorted = 0;
}

static sig_atomic_t filc_stw_gen;

/* Caller holds filc_thr_mu. */
static void filc_thr_unlink(filc_thr *t)
{
    filc_thr *prev = NULL;
    filc_thr *p;
    for (p = filc_threads; p && p != t; p = p->next)
        prev = p;
    if (!p)
        return;
    if (prev)
        prev->next = t->next;
    else
        filc_threads = t->next;
    filc_cnt_add(&filc_nthreads, -1);
}

/* Runs on the exiting thread. Taking filc_mu waits out a collection,
 * which walks the list without filc_thr_mu. */
static void filc_thread_exit(void *arg)
{
    filc_thr *t = filc_me;
    (void)arg;
    if (!t)
        return;
    filc_lock();
    filc_drop_thread_state(t);
    filc_me = NULL;
    filc_compiler_barrier();
    pthread_mutex_lock(&filc_thr_mu);
    filc_thr_unlink(t);
    pthread_mutex_unlock(&filc_thr_mu);
    free(t);
    filc_unlock();
}

/* Send sig (0 only probes) to t. Returns 0 when the kernel says the
 * thread is gone. Entries from before a fork keep the old path. */
static int filc_thr_signal(filc_thr *t, int pid, int sig)
{
    long r;
    if (t->tid > 0 && t->pid == pid) {
        r = filc_syscall(234, pid, t->tid, sig, 0, 0, 0);
        if (r == -3)
            return 0;
        if (r == 0)
            return 1;
    }
    if (sig)
        pthread_kill(t->id, sig);
    return 1;
}

static int filc_others_acked(void)
{
    filc_thr *t;
    int n = 0;
    int live;
    pthread_mutex_lock(&filc_thr_mu);
    live = filc_cnt_load(&filc_nthreads);
    for (t = filc_threads; t; t = t->next) {
        n++;
        if (t == filc_me)
            continue;
        if (t->ack != filc_stw_gen) {
            pthread_mutex_unlock(&filc_thr_mu);
            return 0;
        }
    }
    pthread_mutex_unlock(&filc_thr_mu);
    return n == live;
}

/* One realtime signal per other thread. Queued signals pile up, so this
 * runs only when a thread has been published. Threads already inside
 * the lock notice filc_stop without the signal. With sig 0 this only
 * forgets threads that ended without their exit hook. */
static void filc_stw_kick(int sig)
{
    filc_thr *t, *next;
    int pid = (int)filc_syscall(39, 0, 0, 0, 0, 0, 0);
    pthread_mutex_lock(&filc_thr_mu);
    for (t = filc_threads; t; t = next) {
        next = t->next;
        if (t == filc_me || t->ack == filc_stw_gen)
            continue;
        if (!filc_thr_signal(t, pid, sig)) {
            filc_thr_unlink(t);
            free(t);
        }
    }
    pthread_mutex_unlock(&filc_thr_mu);
}

/* Stop other filc threads without holding filc_mu. Returns 1 when every
 * published thread has snapshotted. On timeout, clear stop and leak. */
static int filc_stw(void)
{
    filc_thr *t;
    int spins, seen = -1;
    if (!filc_stw_ok)
        return 0;
    filc_is_collector = 1;
    if (filc_stw_gen == 0x7fffffff) {
        /* Wrapped. Forget old answers so none matches again. */
        filc_stw_gen = 0;
        pthread_mutex_lock(&filc_thr_mu);
        for (t = filc_threads; t; t = t->next)
            t->ack = 0;
        pthread_mutex_unlock(&filc_thr_mu);
    }
    filc_stw_gen++;
    filc_compiler_barrier();
    filc_stop = filc_stw_gen;
    filc_compiler_barrier();
    for (spins = 0; spins < 100000000; spins++) {
        int n;
        if (filc_others_acked() && filc_cnt_load(&filc_entering) == 0) {
            n = filc_cnt_load(&filc_nthreads);
            filc_compiler_barrier();
            if (filc_others_acked() &&
                filc_cnt_load(&filc_nthreads) == n &&
                filc_cnt_load(&filc_entering) == 0)
                return 1;
        }
        n = filc_cnt_load(&filc_thr_seq);
        if (n != seen) {
            filc_stw_kick(FILC_STW_SIG);
            seen = n;
        } else if ((spins & 0x3fff) == 0x3fff) {
            /* The signal may have reached a thread that was ending. */
            filc_stw_kick(0);
        }
    }
    filc_stop = 0;
    filc_is_collector = 0;
    return 0;
}

static void filc_raise_threshold(void)
{
    size_t t = filc_heap_bytes * 2;
    if (t < 256 * 1024)
        t = 256 * 1024;
    filc_gc_threshold = t;
}

void filc_collect(void)
{
    if (filc_in_gc || filc_inits_running)
        return;
    filc_apply_inits();
    if (filc_in_gc || filc_inits_running)
        return;
    /* Only one thread may collect. A second collector could be parked
     * by the first while holding filc_thr_mu. */
    if (!filc_host_cas(&filc_in_gc, 0, 1))
        return;
    filc_lock();
    if (filc_cnt_load(&filc_nthreads) <= 1
        && filc_cnt_load(&filc_entering) == 0 && filc_stacks_known()) {
        filc_gc_finish_roots(0);
        filc_unlock();
    } else {
        int known;
        filc_unlock();
        if (filc_stw()) {
            filc_lock();
            known = filc_stacks_known();
            if (known)
                filc_gc_finish_roots(1);
            filc_stop = 0;
            filc_unlock();
            filc_is_collector = 0;
        }
    }
    filc_raise_threshold();
    filc_compiler_barrier();
    *(volatile int *)&filc_in_gc = 0;
}

size_t filc_freed_count(void)
{
    return filc_freed_objs;
}

static void filc_maybe_gc(void)
{
    if (filc_in_gc || filc_inits_running)
        return;
    if (!filc_inits_done)
        filc_apply_inits();
    if (filc_in_gc || filc_inits_running)
        return;
    if (filc_heap_bytes >= filc_gc_threshold)
        filc_collect();
}

asm(
    ".text\n"
    ".globl filc_spill_regs\n"
    "filc_spill_regs:\n"
    "mov %rbx, (%rdi)\n"
    "mov %rbp, 8(%rdi)\n"
    "mov %r12, 16(%rdi)\n"
    "mov %r13, 24(%rdi)\n"
    "mov %r14, 32(%rdi)\n"
    "mov %r15, 40(%rdi)\n"
    "ret\n"
    ".globl filc_raw_setjmp\n"
    "filc_raw_setjmp:\n"
    "mov %rbx, (%rdi)\n"
    "mov (%rbp), %rax\n"
    "mov %rax, 8(%rdi)\n"
    "mov %r12, 16(%rdi)\n"
    "mov %r13, 24(%rdi)\n"
    "mov %r14, 32(%rdi)\n"
    "mov %r15, 40(%rdi)\n"
    "lea 16(%rbp), %rax\n"
    "mov %rax, 48(%rdi)\n"
    "mov 8(%rbp), %rax\n"
    "mov %rax, 56(%rdi)\n"
    "xor %eax, %eax\n"
    "ret\n"
    ".globl filc_raw_longjmp\n"
    "filc_raw_longjmp:\n"
    "mov (%rdi), %rbx\n"
    "mov 8(%rdi), %rbp\n"
    "mov 16(%rdi), %r12\n"
    "mov 24(%rdi), %r13\n"
    "mov 32(%rdi), %r14\n"
    "mov 40(%rdi), %r15\n"
    "mov 48(%rdi), %rsp\n"
    "mov 56(%rdi), %rdx\n"
    "mov %esi, %eax\n"
    "test %eax, %eax\n"
    "setz %cl\n"
    "movzbl %cl, %ecx\n"
    "add %ecx, %eax\n"
    "jmp *%rdx\n"
    ".globl filc_sig_restore\n"
    "filc_sig_restore:\n"
    "mov $15, %rax\n"
    "syscall\n"
);
