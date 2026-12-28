/* Included by filc_rt.c. Checked printf and scanf walks. The scanner
 * itself is filc_scan.inc. */

/* Bytes from ptr to the end of the object. One-past returns 0.
 * Read-only and out-of-range panic. The lock is not held on return. */
static size_t filc_writable_tail(void *lower, void *ptr)
{
    filc_object *o;
    uintptr_t p, lo, hi;
    size_t avail;
    if (!filc_inits_done)
        filc_apply_inits();
    filc_lock();
    o = filc_need(lower, "bad capability");
    if (o->flags & FILC_READONLY) {
        filc_unlock();
        filc_panic("write to read-only");
    }
    p = (uintptr_t)ptr;
    lo = (uintptr_t)o->payload;
    hi = lo + o->size;
    if (p < lo || p > hi) {
        filc_unlock();
        filc_panic("out of bounds");
    }
    avail = (size_t)(hi - p);
    filc_unlock();
    return avail;
}

/* Direct printf records each argument, then filc_fmt_end walks the
 * format. vprintf, vdprintf, and an indirect printf walk the same conversions.
 * A pointer argument takes one capability. An int is recorded so a
 * .* precision and a positional %N$ can name it. A double or a long
 * double only advances the argument list, so the next %s stays aligned.
 * A positional %N$ in vprintf or an indirect printf is replayed from
 * the va_list offsets. The pointer is matched to a capability that
 * frame passed. A direct call uses the recorded argument. */
#define FILC_FMT_MAX 64
static __thread int filc_fmt_n;
static __thread const char *filc_fmt_s;
/* Wide formats are narrowed to ASCII specifiers for the same walker.
 * The buffer is thread-local and freed when the walk finishes. */
static __thread char *filc_fmt_narrow;
static __thread const wchar_t *filc_scan_wfmt;
static __thread void *filc_scan_wfmt_cap;
static __thread void *filc_scan_va_save;
static __thread int filc_scan_va_idx0;
static __thread int filc_scan_va_depth0;
static __thread char filc_fmt_isptr[FILC_FMT_MAX];
static __thread char filc_fmt_isint[FILC_FMT_MAX];
static __thread int filc_fmt_intv[FILC_FMT_MAX];
static __thread void *filc_fmt_cap[FILC_FMT_MAX];
static __thread void *filc_fmt_arg[FILC_FMT_MAX];

static void filc_fmt_drop(void)
{
    if (filc_fmt_narrow) {
        free(filc_fmt_narrow);
        filc_fmt_narrow = NULL;
    }
    filc_fmt_s = NULL;
    filc_scan_wfmt = NULL;
    filc_scan_wfmt_cap = NULL;
}

void filc_fmt_begin(void *lower, const char *fmt)
{
    filc_fmt_drop();
    filc_strlen(lower, fmt);
    filc_fmt_n = 0;
    filc_fmt_s = fmt;
    filc_scan_wfmt = NULL;
    filc_scan_wfmt_cap = NULL;
}

/* A wchar above ASCII is a literal, not a conversion. The original
 * wide format is what libc prints. This copy exists only for the walk. */
void filc_wfmt_begin(void *lower, const wchar_t *fmt)
{
    size_t n, i;
    char *b;
    filc_fmt_drop();
    filc_scan_wfmt = fmt;
    filc_scan_wfmt_cap = lower;
    n = filc_wcslen(lower, fmt);
    filc_need_room(n, 1);
    b = (char *)malloc(n + 1);
    if (!b)
        filc_panic("out of memory");
    for (i = 0; i < n; i++) {
        wchar_t c = fmt[i];
        b[i] = (c > 0 && c < 128) ? (char)c : 'x';
    }
    b[n] = 0;
    filc_fmt_narrow = b;
    filc_fmt_n = 0;
    filc_fmt_s = b;
}

void filc_fmt_ptr(void *lower, void *p)
{
    if (filc_fmt_n >= FILC_FMT_MAX)
        filc_panic("out of bounds");
    filc_fmt_isptr[filc_fmt_n] = 1;
    filc_fmt_isint[filc_fmt_n] = 0;
    filc_fmt_cap[filc_fmt_n] = lower;
    filc_fmt_arg[filc_fmt_n] = p;
    filc_fmt_n++;
}

void filc_fmt_skip(void)
{
    if (filc_fmt_n >= FILC_FMT_MAX)
        filc_panic("out of bounds");
    filc_fmt_isptr[filc_fmt_n] = 0;
    filc_fmt_isint[filc_fmt_n] = 0;
    filc_fmt_cap[filc_fmt_n] = NULL;
    filc_fmt_arg[filc_fmt_n] = NULL;
    filc_fmt_n++;
}

void filc_fmt_int(int v)
{
    if (filc_fmt_n >= FILC_FMT_MAX)
        filc_panic("out of bounds");
    filc_fmt_isptr[filc_fmt_n] = 0;
    filc_fmt_isint[filc_fmt_n] = 1;
    filc_fmt_intv[filc_fmt_n] = v;
    filc_fmt_cap[filc_fmt_n] = NULL;
    filc_fmt_arg[filc_fmt_n] = NULL;
    filc_fmt_n++;
}

static int filc_fmt_take(int *pi)
{
    int i;
    i = *pi;
    if (i < 0 || i >= filc_fmt_n)
        filc_panic("out of bounds");
    *pi = i + 1;
    return i;
}

/* 1 if s is at N$ or *N$ (N starts at 1). That form is positional. */
static int filc_fmt_pos(const char *s)
{
    if (*s == '*')
        s++;
    if (*s < '1' || *s > '9')
        return 0;
    while (*s >= '0' && *s <= '9')
        s++;
    return *s == '$';
}

/* cls 0 is a general register, 1 a double, 2 a long double.
 * want_ptr means this argument is a pointer. Mode 0 then requires a
 * recorded pointer. Modes 1 and 2 va_arg it and take one capability.
 * __va_arg is instrumented, so each va_arg gets its own one-entry
 * frame. That frame is popped before the capability is read, or the
 * caller's caps would be hidden. */
static void *filc_fmt_advance(int cls, va_list *ap, void *base)
{
    void *p;
    filc_call_push();
    filc_call_set(0, base);
    if (cls == 1) {
        (void)va_arg(*ap, double);
        p = NULL;
    } else if (cls == 2) {
        (void)va_arg(*ap, long double);
        p = NULL;
    } else {
        p = va_arg(*ap, void *);
    }
    filc_call_pop();
    return p;
}

static void filc_fmt_consume(int mode, va_list *ap, int *ai, int *cap_i,
    void *save, int cls, int want_ptr, void **ocap, void **op)
{
    void *p;
    int i;
    if (mode == 0) {
        i = filc_fmt_take(ai);
        if (!want_ptr)
            return;
        if (!filc_fmt_isptr[i])
            filc_panic("out of bounds");
        if (ocap)
            *ocap = filc_fmt_cap[i];
        if (op)
            *op = filc_fmt_arg[i];
        return;
    }
    p = filc_fmt_advance(cls, ap, (void *)*ap);
    if (!want_ptr)
        return;
    if (op)
        *op = p;
    if (mode == 1) {
        if (ocap)
            *ocap = filc_call_get(*cap_i);
        (*cap_i)++;
    } else if (ocap) {
        *ocap = filc_take_save(save);
    }
}

static int filc_fmt_is_spec(char c)
{
    switch (c) {
    case 'd': case 'i': case 'u': case 'o': case 'x': case 'X':
    case 'f': case 'F': case 'e': case 'E': case 'g': case 'G':
    case 'a': case 'A': case 'c': case 's': case 'p': case 'n':
    case 'm': case 'S': case 'C':
        return 1;
    default:
        return 0;
    }
}

/* 1 if any conversion uses N$ or *N$. A literal $ outside % does not. */
static int filc_fmt_has_pos(const char *s)
{
    if (!s)
        return 0;
    while (*s) {
        if (*s != '%') {
            s++;
            continue;
        }
        s++;
        if (*s == '%') {
            s++;
            continue;
        }
        while (*s && !filc_fmt_is_spec(*s)) {
            if (*s == '$')
                return 1;
            if (*s == '%')
                break;
            s++;
        }
        if (*s && filc_fmt_is_spec(*s))
            s++;
    }
    return 0;
}

/* N$ at *ps. N is 1..FILC_FMT_MAX. *idx is N-1. */
static int filc_fmt_dollar(const char **ps, int *idx)
{
    const char *s;
    int n;

    s = *ps;
    if (*s < '1' || *s > '9')
        return 0;
    n = 0;
    while (*s >= '0' && *s <= '9') {
        n = n * 10 + (*s - '0');
        if (n > FILC_FMT_MAX)
            filc_panic("out of bounds");
        s++;
    }
    if (*s != '$')
        return 0;
    *idx = n - 1;
    *ps = s + 1;
    return 1;
}

static int filc_fmt_len(const char **ps)
{
    const char *s;
    int len;

    s = *ps;
    len = 0;
    if (*s == 'h') {
        s++;
        if (*s == 'h') {
            len = 1;
            s++;
        } else {
            len = 2;
        }
    } else if (*s == 'l') {
        s++;
        if (*s == 'l') {
            len = 4;
            s++;
        } else {
            len = 3;
        }
    } else if (*s == 'z' || *s == 't' || *s == 'j' || *s == 'q') {
        len = (*s == 'q') ? 4 : 5;
        s++;
    } else if (*s == 'L') {
        len = 6;
        s++;
    }
    *ps = s;
    return len;
}

static size_t filc_fmt_nsize(int len)
{
    if (len == 1)
        return 1;
    if (len == 2)
        return 2;
    if (len >= 3)
        return 8;
    return 4;
}

static int filc_fmt_int_at(int idx)
{
    if (idx < 0 || idx >= filc_fmt_n || !filc_fmt_isint[idx])
        filc_panic("out of bounds");
    return filc_fmt_intv[idx];
}

static int filc_fmt_next_int(int *ai)
{
    return filc_fmt_int_at(filc_fmt_take(ai));
}

static int filc_fmt_va_int(va_list *ap)
{
    void *p;

    p = filc_fmt_advance(0, ap, (void *)*ap);
    return (int)(intptr_t)p;
}

static int filc_fmt_read_int(int mode, va_list *ap, int *ai)
{
    if (mode == 0)
        return filc_fmt_next_int(ai);
    return filc_fmt_va_int(ap);
}

/* A negative precision is the same as omitting it. */
static void filc_fmt_set_prec(int v, int *has_prec, long *prec)
{
    if (v < 0) {
        *has_prec = 0;
        *prec = 0;
        return;
    }
    *has_prec = 1;
    *prec = (long)v;
}

static void filc_fmt_digits(const char **ps, int *has_prec, long *prec)
{
    const char *s;

    s = *ps;
    *has_prec = 1;
    *prec = 0;
    while (*s >= '0' && *s <= '9') {
        if (*prec <= 1000000000L)
            *prec = *prec * 10 + (long)(*s - '0');
        if (*prec > 1000000000L)
            *has_prec = 0;
        s++;
    }
    *ps = s;
}

static void filc_fmt_string(void *cap, void *p, int wide, int has_prec,
    long prec)
{
    if (!has_prec) {
        if (wide)
            filc_wcslen(cap, (const wchar_t *)p);
        else
            filc_strlen(cap, (const char *)p);
        return;
    }
    if (wide)
        filc_check(cap, p, filc_wbytes((size_t)prec), 0);
    else
        filc_check(cap, p, (size_t)prec, 0);
}

static void filc_fmt_arg_ptr(int idx, void **cap, void **p)
{
    if (idx < 0 || idx >= filc_fmt_n || !filc_fmt_isptr[idx])
        filc_panic("out of bounds");
    *cap = filc_fmt_cap[idx];
    *p = filc_fmt_arg[idx];
}

/* Direct printf. Every conversion may name its argument with N$.
 * A * or .* without N$ still consumes the next recorded argument. */
static void filc_fmt_walk_pos0(void)
{
    const char *s;
    int ai;

    s = filc_fmt_s;
    ai = 0;
    while (s && *s) {
        int data, data_set, warg, parg, v, len, has_prec, wide;
        long prec;
        char spec;
        void *cap, *p;

        if (*s != '%') {
            s++;
            continue;
        }
        s++;
        if (*s == '%') {
            s++;
            continue;
        }
        data = -1;
        data_set = filc_fmt_dollar(&s, &data);
        while (*s == '-' || *s == '+' || *s == ' ' || *s == '#'
            || *s == '0' || *s == '\'' || *s == 'I')
            s++;
        if (*s == '*') {
            s++;
            if (filc_fmt_dollar(&s, &warg))
                (void)filc_fmt_int_at(warg);
            else
                (void)filc_fmt_next_int(&ai);
        } else {
            while (*s >= '0' && *s <= '9')
                s++;
        }
        has_prec = 0;
        prec = 0;
        if (*s == '.') {
            s++;
            if (*s == '*') {
                s++;
                if (filc_fmt_dollar(&s, &parg))
                    v = filc_fmt_int_at(parg);
                else
                    v = filc_fmt_next_int(&ai);
                filc_fmt_set_prec(v, &has_prec, &prec);
            } else {
                filc_fmt_digits(&s, &has_prec, &prec);
            }
        }
        len = filc_fmt_len(&s);
        spec = *s;
        if (spec == 0)
            filc_panic("out of bounds");
        s++;
        if (spec == 'm')
            continue;
        if (!data_set)
            data = filc_fmt_take(&ai);
        wide = (spec == 'S') || (spec == 's' && len == 3);
        if (spec == 's' || spec == 'S') {
            filc_fmt_arg_ptr(data, &cap, &p);
            filc_fmt_string(cap, p, wide, has_prec, prec);
            continue;
        }
        if (spec == 'n') {
            filc_fmt_arg_ptr(data, &cap, &p);
            filc_check(cap, p, filc_fmt_nsize(len), 1);
            continue;
        }
        if (data < 0 || data >= filc_fmt_n)
            filc_panic("out of bounds");
    }
}

/* x86_64 SysV va_list, replayed from a copy of the offsets. The
 * caller's va_list stays where glibc will read it. Class 0 is a
 * general register, 1 a double, 2 a long double (memory). An
 * argument the format never names is a general register. */
struct filc_va_sim {
    unsigned gp;
    unsigned fp;
    char *ov;
    char *reg;
};

static void *filc_va_overflow(struct filc_va_sim *v, int size, int align)
{
    char *p;
    unsigned long u, a;

    if (!v->ov)
        filc_panic("out of bounds");
    size = (size + 7) & ~7;
    align = (align + 7) & ~7;
    p = v->ov + size;
    a = (unsigned long)align;
    u = (unsigned long)p;
    u = (u + a - 1) & -a;
    p += u - (unsigned long)p;
    v->ov = p;
    return p - size;
}

static void *filc_va_take_slot(struct filc_va_sim *v, int cls)
{
    if (cls == 2)
        return filc_va_overflow(v, 16, 16);
    if (cls == 1) {
        if (v->fp < 48u + 128u) {
            v->fp += 16;
            if (!v->reg)
                filc_panic("out of bounds");
            return v->reg + v->fp - 16;
        }
        return filc_va_overflow(v, 8, 8);
    }
    if (v->gp + 8 <= 48) {
        v->gp += 8;
        if (!v->reg)
            filc_panic("out of bounds");
        return v->reg + v->gp - 8;
    }
    return filc_va_overflow(v, 8, 8);
}

static void *filc_va_arg_slot(const struct filc_va_sim *base,
    const signed char *cls, int idx)
{
    struct filc_va_sim v;
    int i;
    void *slot;

    if (idx < 0 || idx >= FILC_FMT_MAX)
        filc_panic("out of bounds");
    v = *base;
    slot = NULL;
    for (i = 0; i <= idx; i++) {
        int c;
        c = cls[i];
        if (c < 0)
            c = 0;
        slot = filc_va_take_slot(&v, c);
    }
    return slot;
}

static int filc_va_slot_int(void *slot)
{
    int v;
    memcpy(&v, slot, sizeof v);
    return v;
}

static void *filc_va_slot_ptr(void *slot)
{
    void *p;
    memcpy(&p, slot, sizeof p);
    return p;
}

/* The pointer value has to land in a capability this frame passed.
 * The smallest such object wins. A forged pointer into one of those
 * objects is accepted: the alternative is leaving glibc unchecked. */
static void *filc_fmt_cap_hold(int depth, int from, void *p)
{
    int i;
    void *best;
    size_t best_sz;
    uintptr_t addr;

    if (!p)
        filc_panic("null capability");
    if (depth < 0 || depth >= call_depth)
        filc_panic("out of bounds");
    if (from < 0)
        from = 0;
    best = NULL;
    best_sz = ~(size_t)0;
    addr = (uintptr_t)p;
    filc_lock();
    for (i = from; i < call_n[depth]; i++) {
        void *cap;
        filc_object *o;
        uintptr_t lo, hi;
        cap = call_caps[depth][i];
        if (!cap)
            continue;
        o = filc_lookup(cap);
        if (!o || (o->flags & FILC_FREE) || o->size == 0)
            continue;
        lo = (uintptr_t)o->payload;
        hi = lo + o->size;
        if (addr >= lo && addr < hi && o->size < best_sz) {
            best = cap;
            best_sz = o->size;
        }
    }
    filc_unlock();
    if (!best)
        filc_panic("out of bounds");
    return best;
}

static int filc_fmt_spec_cls(char spec, int len)
{
    if (spec == 'a' || spec == 'A' || spec == 'e' || spec == 'E'
        || spec == 'f' || spec == 'F' || spec == 'g' || spec == 'G')
        return (len == 6) ? 2 : 1;
    return 0;
}

static void filc_fmt_cls_set(signed char *cls, int idx, int c)
{
    if (idx < 0 || idx >= FILC_FMT_MAX)
        filc_panic("out of bounds");
    if (cls[idx] >= 0 && cls[idx] != (signed char)c)
        filc_panic("unchecked printf");
    cls[idx] = (signed char)c;
}

static int filc_fmt_seq_idx(int *ai)
{
    int i;
    i = *ai;
    if (i < 0 || i >= FILC_FMT_MAX)
        filc_panic("out of bounds");
    *ai = i + 1;
    return i;
}

/* Mode 1 reads this call's frame, starting at the first variadic
 * pointer. Mode 2 reads the frame va_start bound to the save area.
 * Pass 0 only records classes. Pass 1 checks %s, %S, and %n. A
 * later %f has to classify its argument before an earlier %s is
 * located, so the two passes cannot be one walk. */
static void filc_fmt_pos_va_pass(const struct filc_va_sim *base,
    signed char *cls, int pass, int depth, int from)
{
    const char *s;
    int ai;

    s = filc_fmt_s;
    ai = 0;
    while (s && *s) {
        int data, data_set, arg, v, len, has_prec, wide;
        long prec;
        char spec;
        void *slot, *cap, *p;

        if (*s != '%') {
            s++;
            continue;
        }
        s++;
        if (*s == '%') {
            s++;
            continue;
        }
        data = -1;
        data_set = filc_fmt_dollar(&s, &data);
        while (*s == '-' || *s == '+' || *s == ' ' || *s == '#'
            || *s == '0' || *s == '\'' || *s == 'I')
            s++;
        if (*s == '*') {
            s++;
            if (!filc_fmt_dollar(&s, &arg))
                arg = filc_fmt_seq_idx(&ai);
            if (pass == 0)
                filc_fmt_cls_set(cls, arg, 0);
        } else {
            while (*s >= '0' && *s <= '9')
                s++;
        }
        has_prec = 0;
        prec = 0;
        if (*s == '.') {
            s++;
            if (*s == '*') {
                s++;
                if (!filc_fmt_dollar(&s, &arg))
                    arg = filc_fmt_seq_idx(&ai);
                if (pass == 0)
                    filc_fmt_cls_set(cls, arg, 0);
                else {
                    slot = filc_va_arg_slot(base, cls, arg);
                    v = filc_va_slot_int(slot);
                    filc_fmt_set_prec(v, &has_prec, &prec);
                }
            } else {
                filc_fmt_digits(&s, &has_prec, &prec);
            }
        }
        len = filc_fmt_len(&s);
        spec = *s;
        if (spec == 0)
            filc_panic("out of bounds");
        s++;
        if (spec == 'm')
            continue;
        if (!data_set)
            data = filc_fmt_seq_idx(&ai);
        if (pass == 0) {
            filc_fmt_cls_set(cls, data, filc_fmt_spec_cls(spec, len));
            continue;
        }
        wide = (spec == 'S') || (spec == 's' && len == 3);
        if (spec != 's' && spec != 'S' && spec != 'n')
            continue;
        slot = filc_va_arg_slot(base, cls, data);
        p = filc_va_slot_ptr(slot);
        cap = filc_fmt_cap_hold(depth, from, p);
        if (spec == 'n')
            filc_check(cap, p, filc_fmt_nsize(len), 1);
        else
            filc_fmt_string(cap, p, wide, has_prec, prec);
    }
}

static int filc_fmt_va_frame(int mode, int cap_i, void *save, int *from)
{
    int i;
    if (mode == 1) {
        if (call_depth <= 0)
            filc_panic("out of bounds");
        *from = cap_i;
        return call_depth - 1;
    }
    if (!save)
        filc_panic("out of bounds");
    for (i = 0; i < filc_va_nbinds; i++) {
        int depth;
        if (filc_va_binds[i].save != save)
            continue;
        depth = filc_va_binds[i].depth;
        if (depth < 0 || depth >= call_depth)
            filc_panic("out of bounds");
        *from = call_va_idx[depth];
        return depth;
    }
    filc_panic("out of bounds");
    return -1;
}

static void filc_va_sim_load(struct filc_va_sim *v, va_list *ap)
{
    char *b;
    if (!ap)
        filc_panic("out of bounds");
    b = (char *)*ap;
    v->gp = *(unsigned *)(b + 0);
    v->fp = *(unsigned *)(b + 4);
    v->ov = *(char **)(b + 8);
    v->reg = *(char **)(b + 16);
}

static void filc_fmt_walk_pos_va(int mode, va_list *ap, int cap_i, void *save)
{
    struct filc_va_sim base;
    signed char cls[FILC_FMT_MAX];
    int depth, from, i;

#if !defined(__x86_64__)
    (void)mode;
    (void)ap;
    (void)cap_i;
    (void)save;
    (void)base;
    (void)cls;
    (void)depth;
    (void)from;
    (void)i;
    filc_panic("out of bounds");
#else
    for (i = 0; i < FILC_FMT_MAX; i++)
        cls[i] = -1;
    filc_va_sim_load(&base, ap);
    depth = filc_fmt_va_frame(mode, cap_i, save, &from);
    filc_fmt_pos_va_pass(&base, cls, 0, depth, from);
    filc_fmt_pos_va_pass(&base, cls, 1, depth, from);
#endif
}

/* mode 0: arguments recorded by filc_fmt_ptr and filc_fmt_int.
 * mode 1: this call's frame (indirect printf). mode 2: the va_list
 * save area bound at va_start (vprintf and a wrapper that passes
 * the va_list on). */
static void filc_fmt_walk(int mode, va_list *ap, int cap_i, void *save)
{
    const char *s;
    int ai;

    s = filc_fmt_s;
    ai = 0;
    if (!s) {
        filc_fmt_drop();
        return;
    }
    if (filc_fmt_has_pos(s)) {
        if (mode == 0)
            filc_fmt_walk_pos0();
        else
            filc_fmt_walk_pos_va(mode, ap, cap_i, save);
        filc_fmt_drop();
        return;
    }
    while (*s) {
        int has_prec, len, cls, want;
        long prec;
        char spec;
        void *cap, *p;

        if (*s != '%') {
            s++;
            continue;
        }
        s++;
        if (*s == '%') {
            s++;
            continue;
        }
        while (*s == '-' || *s == '+' || *s == ' ' || *s == '#'
            || *s == '0' || *s == '\'' || *s == 'I')
            s++;
        /* has_pos already walked a format that contains $. A $ that
         * still reaches here was not claimed. A direct call panics.
         * vprintf and an indirect printf stop, so a terminated string
         * in that missed form still prints. */
        if (filc_fmt_pos(s)) {
            if (mode == 0)
                filc_panic("unchecked printf");
            filc_fmt_drop();
            return;
        }
        if (*s == '*') {
            filc_fmt_consume(mode, ap, &ai, &cap_i, save, 0, 0, NULL, NULL);
            s++;
        } else {
            while (*s >= '0' && *s <= '9')
                s++;
        }
        has_prec = 0;
        prec = 0;
        if (*s == '.') {
            s++;
            if (filc_fmt_pos(s)) {
                if (mode == 0)
                    filc_panic("unchecked printf");
                filc_fmt_drop();
                return;
            }
            if (*s == '*') {
                filc_fmt_set_prec(filc_fmt_read_int(mode, ap, &ai),
                    &has_prec, &prec);
                s++;
            } else {
                filc_fmt_digits(&s, &has_prec, &prec);
            }
        }
        len = 0;
        if (*s == 'h') {
            s++;
            if (*s == 'h') {
                len = 1;
                s++;
            } else {
                len = 2;
            }
        } else if (*s == 'l') {
            s++;
            if (*s == 'l') {
                len = 4;
                s++;
            } else {
                len = 3;
            }
        } else if (*s == 'z' || *s == 't' || *s == 'j' || *s == 'q') {
            len = (*s == 'q') ? 4 : 5;
            s++;
        } else if (*s == 'L') {
            len = 6;
            s++;
        }
        spec = *s;
        if (spec == 0)
            filc_panic("out of bounds");
        s++;
        if (spec == 'm')
            continue;
        /* %ls and %S are wide strings. %p is a pointer too. Mode 0
         * still does not require a recorded pointer for %p. %lc is a
         * wint_t and stays a general-register argument. */
        want = (spec == 'n') || (spec == 's') || (spec == 'S');
        if (mode != 0 && spec == 'p')
            want = 1;
        if (spec == 's' || spec == 'n' || spec == 'p' || spec == 'S') {
            cap = NULL;
            p = NULL;
            filc_fmt_consume(mode, ap, &ai, &cap_i, save, 0, want, &cap, &p);
            if (spec == 'S' || (spec == 's' && len == 3))
                filc_fmt_string(cap, p, 1, has_prec, prec);
            else if (spec == 's')
                filc_fmt_string(cap, p, 0, has_prec, prec);
            else if (spec == 'n')
                filc_check(cap, p, filc_fmt_nsize(len), 1);
            continue;
        }
        cls = 0;
        if (spec == 'a' || spec == 'A' || spec == 'e' || spec == 'E'
            || spec == 'f' || spec == 'F' || spec == 'g' || spec == 'G')
            cls = (len == 6) ? 2 : 1;
        filc_fmt_consume(mode, ap, &ai, &cap_i, save, cls, 0, NULL, NULL);
    }
    filc_fmt_drop();
}

void filc_fmt_end(void)
{
    filc_fmt_walk(0, NULL, 0, NULL);
}

static void filc_fmt_va(int mode, va_list *ap, int cap_i, void *save)
{
    void *base;
    base = (void *)*ap;
    filc_cover(base, sizeof(va_list), 0);
    filc_fmt_walk(mode, ap, cap_i, save);
    filc_uncover(base);
}

/* Check each %s and %n hidden in ap. The format was recorded by
 * filc_fmt_begin. x86_64 keeps reg_save_area at offset 16. */
void filc_vprint(void *al, va_list ap)
{
    va_list aq;
    void *save;
    filc_check(al, ap, sizeof(va_list), 1);
#if defined(__x86_64__)
    save = *(void **)((char *)ap + 16);
#else
    (void)save;
    filc_panic("out of bounds");
#endif
    va_copy(aq, ap);
    filc_fmt_va(2, &aq, 0, save);
    va_end(aq);
}

/* Indirect printf. var_cap is the first variadic pointer. An int
 * argument is not a capability, so it does not advance that index. */
static void filc_fmt_indirect(int fmt_cap, const char *fmt, va_list ap,
    int var_cap)
{
    va_list aq;
    filc_fmt_begin(filc_call_get(fmt_cap), fmt);
    va_copy(aq, ap);
    filc_fmt_va(1, &aq, var_cap, NULL);
    va_end(aq);
}

/* scanf integer size. len matches the printf walker: 0 int, 1 hh, 2 h,
 * 3 l, 4 ll, 5 z/t/j, 6 L. */
static size_t filc_scan_int_size(int len)
{
    if (len == 1)
        return 1;
    if (len == 2)
        return 2;
    if (len == 4)
        return 8;
    if (len == 3 || len == 5)
        return sizeof(long);
    if (len == 6)
        filc_panic("unchecked sscanf");
    return 4;
}

static int filc_scan_len(const char **ps)
{
    const char *s;
    int len;
    s = *ps;
    len = 0;
    if (*s == 'h') {
        s++;
        if (*s == 'h') {
            len = 1;
            s++;
        } else {
            len = 2;
        }
    } else if (*s == 'l') {
        s++;
        if (*s == 'l') {
            len = 4;
            s++;
        } else {
            len = 3;
        }
    } else if (*s == 'z' || *s == 't' || *s == 'j' || *s == 'q') {
        len = (*s == 'q') ? 4 : 5;
        s++;
    } else if (*s == 'L') {
        len = 6;
        s++;
    }
    *ps = s;
    return len;
}

/* The set runs until the matching ]. A leading ] is a member.
 * A width stores that many bytes plus a NUL, the same rule as %s.
 * No width stores into the remaining destination. %p stores one pointer. */
static int filc_scan_take_m(const char **ps)
{
    if (**ps != 'm')
        return 0;
    (*ps)++;
    return 1;
}

static void filc_scan_set(const char **ps)
{
    const char *s;
    s = *ps;
    if (*s == '^')
        s++;
    if (*s == ']')
        s++;
    while (*s && *s != ']')
        s++;
    if (*s == ']')
        s++;
    *ps = s;
}

/* Width is the maximum field. %s stores width bytes plus a NUL.
 * A missing width checks one writable unit; the scan itself stops
 * at the end of the destination and panics if the field continues. */
static size_t filc_scan_store_size(char spec, int len, long width)
{
    switch (spec) {
    case 'd':
    case 'i':
    case 'u':
    case 'o':
    case 'x':
    case 'X':
    case 'n':
        return filc_scan_int_size(len);
    case 'c':
    case 'C':
        if (spec == 'C' || len == 3)
            return sizeof(wchar_t);
        return (width > 0) ? (size_t)width : 1;
    case 's':
    case 'S':
    case '[':
        if (spec == 'S' || len == 3)
            return filc_wbytes((size_t)(width > 0 ? width : 0) + 1);
        return (size_t)(width > 0 ? width : 0) + 1;
    case 'p':
        return sizeof(void *);
    case 'a':
    case 'e':
    case 'f':
    case 'g':
    case 'A':
    case 'E':
    case 'F':
    case 'G':
        if (len == 6)
            return sizeof(long double);
        if (len == 3 || len == 4)
            return sizeof(double);
        if (len == 0)
            return sizeof(float);
        filc_panic("unchecked sscanf");
    default:
        filc_panic("unchecked sscanf");
    }
    return 0;
}

/* %m asks libc to allocate. The walk records each destination.
 * After libc returns, filc_scan_adopt copies the first n strings
 * into filc objects and frees the libc buffers. exact > 0 is a
 * %mc byte count with no terminator. exact == 0 is strlen+1. */
static __thread void *filc_scan_m_ptr[FILC_FMT_MAX];
static __thread void *filc_scan_m_cap[FILC_FMT_MAX];
static __thread int filc_scan_m_ord[FILC_FMT_MAX];
static __thread int filc_scan_m_exact[FILC_FMT_MAX];
static __thread int filc_scan_m_n;
static __thread int filc_scan_store_i;

/* counts is 0 for %n: glibc stores it and does not add it to the
 * assignment count filc_scan_adopt compares against. */
static void filc_scan_saw_store(void *p, void *cap, int alloc, int exact,
    int counts)
{
    if (alloc) {
        if (filc_scan_m_n >= FILC_FMT_MAX)
            filc_panic("out of bounds");
        filc_scan_m_ptr[filc_scan_m_n] = p;
        filc_scan_m_cap[filc_scan_m_n] = cap;
        filc_scan_m_ord[filc_scan_m_n] = filc_scan_store_i;
        filc_scan_m_exact[filc_scan_m_n] = exact;
        filc_scan_m_n++;
    }
    if (counts)
        filc_scan_store_i++;
}

/* Every scanf destination is a pointer. Numbered arguments are
 * recorded in order for a direct call. vsscanf and an indirect
 * sscanf replay the va_list and match the pointer to a capability
 * that frame passed. %N$* consumes input and stores nothing. */
static void filc_scan_pos_one(int mode, va_list *ap, int cap_i, void *save,
    int idx, size_t sz, int alloc, int exact, int counts)
{
    struct filc_va_sim base;
    signed char cls[FILC_FMT_MAX];
    int depth, from, i;
    void *p, *cap;
    if (mode == 0) {
        if (idx < 0 || idx >= filc_fmt_n || !filc_fmt_isptr[idx])
            filc_panic("out of bounds");
        filc_check(filc_fmt_cap[idx], filc_fmt_arg[idx], sz, 1);
        filc_scan_saw_store(filc_fmt_arg[idx], filc_fmt_cap[idx], alloc, exact,
            counts);
        return;
    }
    for (i = 0; i < FILC_FMT_MAX; i++)
        cls[i] = 0;
    filc_va_sim_load(&base, ap);
    depth = filc_fmt_va_frame(mode, cap_i, save, &from);
    p = filc_va_slot_ptr(filc_va_arg_slot(&base, cls, idx));
    cap = filc_fmt_cap_hold(depth, from, p);
    filc_check(cap, p, sz, 1);
    filc_scan_saw_store(p, cap, alloc, exact, counts);
}

static void filc_scan_walk_pos(int mode, va_list *ap, int cap_i, void *save)
{
    const char *s;
    s = filc_fmt_s;
    while (s && *s) {
        int data, data_set, suppress, alloc, len, exact;
        long width;
        char spec;
        size_t sz;
        if (*s != '%') {
            s++;
            continue;
        }
        s++;
        if (*s == '%') {
            s++;
            continue;
        }
        data = -1;
        data_set = filc_fmt_dollar(&s, &data);
        suppress = 0;
        alloc = 0;
        exact = 0;
        if (*s == '*') {
            suppress = 1;
            s++;
        }
        if (filc_scan_take_m(&s))
            alloc = 1;
        width = -1;
        if (*s >= '0' && *s <= '9') {
            width = 0;
            while (*s >= '0' && *s <= '9') {
                if (width > 100000000L)
                    filc_panic("out of bounds");
                width = width * 10 + (long)(*s - '0');
                s++;
            }
        }
        if (filc_scan_take_m(&s))
            alloc = 1;
        len = filc_scan_len(&s);
        spec = *s;
        if (spec == 0)
            filc_panic("out of bounds");
        s++;
        if (spec == '[')
            filc_scan_set(&s);
        if (alloc) {
            if (suppress
                || (spec != 's' && spec != 'c' && spec != '['
                    && spec != 'S' && spec != 'C'))
                filc_panic("unchecked sscanf");
            sz = sizeof(void *);
            exact = (spec == 'c' || spec == 'C')
                ? (width > 0 ? (int)width : 1) : 0;
        } else if (suppress) {
            continue;
        } else {
            sz = filc_scan_store_size(spec, len, width);
        }
        if (!data_set)
            filc_panic("unchecked sscanf");
        filc_scan_pos_one(mode, ap, cap_i, save, data, sz, alloc, exact,
            spec != 'n');
    }
}

/* mode 0: destinations recorded by filc_fmt_ptr.
 * mode 1: this call's frame (indirect sscanf/fscanf/scanf).
 * mode 2: the va_list save area bound at va_start. */
static void *filc_scan_arg(va_list *ap, void *base);
static void filc_scan_check_one(int *ai, int mode, va_list *ap, int *cap_i,
    void *save, size_t sz, int alloc, int exact, int counts)
{
    void *p, *cap;
    int i;
    if (mode == 1) {
        p = filc_scan_arg(ap, (void *)*ap);
        cap = filc_call_get(*cap_i);
        (*cap_i)++;
    } else if (mode == 2) {
        p = filc_scan_arg(ap, (void *)*ap);
        cap = filc_take_save(save);
    } else {
        i = filc_fmt_take(ai);
        if (!filc_fmt_isptr[i])
            filc_panic("out of bounds");
        p = filc_fmt_arg[i];
        cap = filc_fmt_cap[i];
    }
    filc_check(cap, p, sz, 1);
    filc_scan_saw_store(p, cap, alloc, exact, counts);
}

/* Direct sscanf records destinations with the printf helpers, then
 * calls this. An indirect sscanf passes mode 1 so the pointers come
 * from the va_list and the caps come from the call frame. vsscanf
 * passes mode 2 and the register save area. */
static void filc_scan_walk(int mode, va_list *ap, int cap_i, void *save)
{
    const char *s;
    int ai;

    s = filc_fmt_s;
    ai = 0;
    filc_scan_m_n = 0;
    filc_scan_store_i = 0;
    if (filc_fmt_has_pos(s)) {
        filc_scan_walk_pos(mode, ap, cap_i, save);
        return;
    }
    if (!s) {
        /* A wide format allocated a narrow copy. Narrow scans did not. */
        return;
    }
    while (*s) {
        int suppress, alloc, len, exact;
        long width;
        char spec;
        size_t sz;

        if (*s != '%') {
            s++;
            continue;
        }
        s++;
        if (*s == '%') {
            s++;
            continue;
        }
        suppress = 0;
        alloc = 0;
        exact = 0;
        if (*s == '*') {
            suppress = 1;
            s++;
        }
        if (filc_fmt_pos(s))
            filc_panic("unchecked sscanf");
        if (filc_scan_take_m(&s))
            alloc = 1;
        width = -1;
        if (*s >= '0' && *s <= '9') {
            width = 0;
            while (*s >= '0' && *s <= '9') {
                if (width > 100000000L)
                    filc_panic("out of bounds");
                width = width * 10 + (long)(*s - '0');
                s++;
            }
        }
        if (filc_scan_take_m(&s))
            alloc = 1;
        len = filc_scan_len(&s);
        spec = *s;
        if (spec == 0)
            filc_panic("out of bounds");
        s++;
        if (spec == '[')
            filc_scan_set(&s);
        if (alloc) {
            if (suppress
                || (spec != 's' && spec != 'c' && spec != '['
                    && spec != 'S' && spec != 'C'))
                filc_panic("unchecked sscanf");
            sz = sizeof(void *);
            exact = (spec == 'c' || spec == 'C')
                ? (width > 0 ? (int)width : 1) : 0;
        } else if (suppress) {
            continue;
        } else {
            sz = filc_scan_store_size(spec, len, width);
        }
        filc_scan_check_one(&ai, mode, ap, &cap_i, save, sz, alloc, exact,
            spec != 'n');
    }
}

void filc_scan_end(void)
{
    filc_scan_walk(0, NULL, 0, NULL);
}

/* n is how many conversions libc assigned. Earlier %m results are
 * glibc heap strings. Copy each into a filc object and free the
 * libc buffer. A conversion libc did not assign is left untouched. */
void filc_scan_adopt(int n)
{
    int i;
    for (i = 0; i < filc_scan_m_n; i++) {
        char *g, *d;
        size_t nb;
        if (n < 0 || filc_scan_m_ord[i] >= n)
            continue;
        g = *(char **)filc_scan_m_ptr[i];
        if (!g)
            continue;
        nb = filc_scan_m_exact[i] > 0
            ? (size_t)filc_scan_m_exact[i] : strlen(g) + 1;
        d = filc_malloc(nb);
        if (!d) {
            filc_libc_free(g);
            filc_panic("out of memory");
        }
        memcpy(d, g, nb);
        filc_libc_free(g);
        filc_store_ptr(filc_scan_m_cap[i], filc_scan_m_ptr[i], d,
            (uintptr_t)d);
    }
    filc_scan_m_n = 0;
}

/* __va_arg in libtcc1-filc.a is instrumented. It reads call cap 0 as
 * the va_list. This file is not compiled with -filc, so the call would
 * otherwise see the caller's frame. Cover the list the walk advances
 * (a copy; libc still uses the caller's list) and drop it after.
 * The frame exists only for the va_arg, so mode 1 still reads
 * destination caps from the call that entered the runtime. */
static void *filc_scan_arg(va_list *ap, void *base)
{
    void *p;
    filc_call_push();
    filc_call_set(0, base);
    p = va_arg(*ap, void *);
    filc_call_pop();
    return p;
}

static void filc_scan_va(int mode, va_list *ap, int cap_i, void *save)
{
    void *base;
    base = (void *)*ap;
    filc_cover(base, sizeof(va_list), 0);
    filc_scan_walk(mode, ap, cap_i, save);
    filc_uncover(base);
}

/* Check each destination hidden in ap. The format was recorded by
 * filc_fmt_begin. x86_64 keeps reg_save_area at offset 16. */
void filc_vscan(void *al, va_list ap)
{
    va_list aq;
    void *save;
    filc_check(al, ap, sizeof(va_list), 1);
#if defined(__x86_64__)
    save = *(void **)((char *)ap + 16);
#else
    (void)save;
    filc_panic("unchecked sscanf");
#endif
    va_copy(aq, ap);
    filc_scan_va_save = save;
    filc_scan_va_depth0 = -1;
    filc_scan_va_idx0 = 0;
    {
        int i;
        for (i = 0; i < filc_va_nbinds; i++) {
            if (filc_va_binds[i].save != save)
                continue;
            filc_scan_va_depth0 = filc_va_binds[i].depth;
            if (filc_scan_va_depth0 >= 0 && filc_scan_va_depth0 < call_depth)
                filc_scan_va_idx0 = call_va_idx[filc_scan_va_depth0];
            break;
        }
    }
    filc_scan_va(2, &aq, 0, save);
    va_end(aq);
}

#include "filc_scan.inc"

/* asprintf stores a glibc buffer. Remember the slot, then copy. */
static __thread void *filc_asp_ptr;
static __thread void *filc_asp_cap;
static __thread int filc_asp_on;

void filc_asprintf_arm(void *pl, char **strp)
{
    filc_check(pl, strp, sizeof(void *), 1);
    filc_asp_ptr = strp;
    filc_asp_cap = pl;
    filc_asp_on = 1;
}

/* n is the length glibc reported, not counting the NUL. A negative
 * n leaves the slot alone: glibc's contents are undefined. */
int filc_asprintf_adopt(int n)
{
    char *g, *d;
    void *pl, *strp;
    if (!filc_asp_on)
        return n;
    filc_asp_on = 0;
    if (n < 0)
        return n;
    pl = filc_asp_cap;
    strp = filc_asp_ptr;
    g = *(char **)strp;
    if (!g)
        return n;
    d = filc_malloc((size_t)n + 1);
    if (!d) {
        filc_libc_free(g);
        filc_panic("out of memory");
    }
    memcpy(d, g, (size_t)n + 1);
    filc_libc_free(g);
    filc_store_ptr(pl, strp, d, (uintptr_t)d);
    return n;
}

/* The printed text plus its NUL must fit. vsnprintf never writes past
 * the object; a truncated result is still a panic. */
int filc_sprintf(void *dl, char *dst, const char *fmt, ...)
{
    size_t avail;
    va_list ap;
    int n;
    avail = filc_writable_tail(dl, dst);
    if (avail == 0)
        filc_panic("out of bounds");
    va_start(ap, fmt);
    n = vsnprintf(dst, avail, fmt, ap);
    va_end(ap);
    if (n < 0)
        return n;
    if ((size_t)n >= avail)
        filc_panic("out of bounds");
    return n;
}

int filc_vsprintf(void *dl, char *dst, const char *fmt, va_list ap)
{
    size_t avail;
    int n;
    avail = filc_writable_tail(dl, dst);
    if (avail == 0)
        filc_panic("out of bounds");
    n = vsnprintf(dst, avail, fmt, ap);
    if (n < 0)
        return n;
    if ((size_t)n >= avail)
        filc_panic("out of bounds");
    return n;
}

/* n is the caller's bound, not the printed length. Truncation is fine.
 * snprintf(NULL, 0, ...) is the sizing call and is not a checked write. */
int filc_snprintf(void *dl, char *dst, size_t n, const char *fmt, ...)
{
    va_list ap;
    int r;
    if (!(n == 0 && !dst))
        filc_check(dl, dst, n, 1);
    va_start(ap, fmt);
    r = vsnprintf(dst, n, fmt, ap);
    va_end(ap);
    return r;
}

int filc_vsnprintf(void *dl, char *dst, size_t n, const char *fmt, va_list ap)
{
    if (!(n == 0 && !dst))
        filc_check(dl, dst, n, 1);
    return vsnprintf(dst, n, fmt, ap);
}

/* n counts wchar_t. swprintf(NULL, 0, ...) returns -1 and writes nothing. */
int filc_swprintf(void *dl, wchar_t *dst, size_t n, const wchar_t *fmt, ...)
{
    va_list ap;
    int r;
    if (!(n == 0 && !dst))
        filc_check(dl, dst, filc_wbytes(n), 1);
    va_start(ap, fmt);
    r = vswprintf(dst, n, fmt, ap);
    va_end(ap);
    return r;
}

int filc_vswprintf(void *dl, wchar_t *dst, size_t n, const wchar_t *fmt,
    va_list ap)
{
    if (!(n == 0 && !dst))
        filc_check(dl, dst, filc_wbytes(n), 1);
    return vswprintf(dst, n, fmt, ap);
}

static void filc_wfmt_indirect(int fmt_cap, const wchar_t *fmt, va_list ap,
    int var_cap)
{
    va_list aq;
    filc_wfmt_begin(filc_call_get(fmt_cap), fmt);
    va_copy(aq, ap);
    filc_fmt_va(1, &aq, var_cap, NULL);
    va_end(aq);
}

