/* Included by filc_rt.c. Call frames, stack tracking, setjmp, and
 * va_list capabilities. */


void filc_call_push(void)
{
    if (call_depth >= FILC_MAX_DEPTH)
        filc_panic("call depth");
    call_n[call_depth] = 0;
    call_va_idx[call_depth] = 0;
    call_va_own[call_depth] = 0;
    call_depth++;
}

void filc_call_set(int idx, void *lower)
{
    int d, n;
    if (call_depth <= 0)
        filc_panic("no call frame");
    if (idx < 0 || idx >= FILC_MAX_PTR_ARGS)
        filc_panic("too many pointer args");
    d = call_depth - 1;
    n = call_n[d];
    if (idx >= n) {
        while (n < idx)
            call_caps[d][n++] = NULL;
        call_caps[d][idx] = lower;
        /* Publish the slot before the count that exposes it. */
        filc_compiler_barrier();
        call_n[d] = idx + 1;
        return;
    }
    call_caps[d][idx] = lower;
}

void *filc_call_get(int idx)
{
    /* A foreign caller (the CRT, pthread, a signal) has no capability
     * frame. Pointer parameters then carry a null lower. Using one
     * panics at the check, which is safer than inventing a capability. */
    if (call_depth <= 0 || idx < 0 || idx >= FILC_MAX_PTR_ARGS)
        return NULL;
    return filc_call_cap(call_depth - 1, idx);
}

void filc_call_pop(void)
{
    int i;

    if (call_depth <= 0)
        filc_panic("call underflow");
    call_depth--;
    /* The popped frame's depth index is free for the next push.
     * A bind that still names it would hand out the next frame's caps. */
    i = 0;
    while (i < filc_va_nbinds) {
        if (filc_va_binds[i].depth >= call_depth) {
            filc_va_binds[i] = filc_va_binds[--filc_va_nbinds];
            continue;
        }
        i++;
    }
    /* filc_ret_cap is intentionally left alone */
}

void filc_set_ret(void *lower)
{
    filc_ret_cap = lower;
}

void *filc_get_ret(void)
{
    return filc_ret_cap;
}

void filc_set_ret_n(int n)
{
    int i;
    if (n < 0 || n > FILC_MAX_RET_CAPS)
        filc_panic("too many return caps");
    for (i = 0; i < FILC_MAX_RET_CAPS; i++)
        filc_ret_caps[i] = NULL;
    filc_ret_n = n;
}

void filc_set_ret_at(int idx, void *lower)
{
    if (idx < 0 || idx >= filc_ret_n)
        filc_panic("return cap index");
    filc_ret_caps[idx] = lower;
}

void *filc_get_ret_at(int idx)
{
    if (idx < 0 || idx >= filc_ret_n)
        return NULL;
    return filc_ret_caps[idx];
}

/* Cover argv and each argument string. The returned lower is the argv
 * array itself (lower == payload). Called from main, which has no
 * caller capability frame. */
/* Stack objects are tracked per thread so a function can drop every
 * object it covered, including ones created on untaken branches (those
 * were never tracked). The mark is the depth at function entry. */
static __thread void **track_stk;
static __thread int track_n, track_cap;
/* Open-addressed set of the entries in track_stk. */
static __thread void **track_set;
static __thread unsigned track_set_n;
/* No entry of track_stk is below this address. */
static __thread uintptr_t track_low;

#define filc_track_slot(p) \
    ((unsigned)((((uintptr_t)(p) >> 3) * (uintptr_t)0x9E3779B97F4A7C15ull) \
        >> 32) & (track_set_n - 1))

static void filc_track_put(void *p)
{
    unsigned i = filc_track_slot(p);
    while (track_set[i])
        i = (i + 1) & (track_set_n - 1);
    track_set[i] = p;
}

/* Backward-shift deletion keeps later probe chains reachable. */
static void filc_track_del(void *p)
{
    unsigned mask = track_set_n - 1;
    unsigned i, j, k;
    for (i = filc_track_slot(p); track_set[i] != p; i = (i + 1) & mask)
        if (!track_set[i])
            return;
    j = i;
    for (;;) {
        j = (j + 1) & mask;
        if (!track_set[j])
            break;
        k = filc_track_slot(track_set[j]);
        if (((j - k) & mask) >= ((j - i) & mask)) {
            track_set[i] = track_set[j];
            i = j;
        }
    }
    track_set[i] = NULL;
}

static void filc_track_grow(void)
{
    unsigned n = track_set_n ? track_set_n * 2 : 64;
    void **p = (void **)calloc(n, sizeof(*p));
    int i;
    if (!p)
        filc_panic("out of memory");
    free(track_set);
    track_set = p;
    track_set_n = n;
    for (i = 0; i < track_n; i++)
        filc_track_put(track_stk[i]);
}

void filc_track(void *lower)
{
    unsigned i;
    if (!lower)
        return;
    /* Loops re-cover the same stack address. One entry is enough. */
    i = 0;
    if (track_set_n) {
        for (i = filc_track_slot(lower); track_set[i];
             i = (i + 1) & (track_set_n - 1))
            if (track_set[i] == lower)
                return;
    }
    if (track_n >= track_cap) {
        int nc = track_cap ? track_cap * 2 : 32;
        void **p = (void **)realloc(track_stk, (size_t)nc * sizeof(void *));
        if (!p)
            filc_panic("out of memory");
        track_stk = p;
        track_cap = nc;
    }
    if ((unsigned)(track_n + 1) * 2 > track_set_n) {
        filc_track_grow();
        filc_track_put(lower);
    } else {
        track_set[i] = lower;
    }
    if (track_n == 0 || (uintptr_t)lower < track_low)
        track_low = (uintptr_t)lower;
    track_stk[track_n++] = lower;
}

void *filc_track_mark(void)
{
    return (void *)(uintptr_t)track_n;
}

/* Backward goto reads a mark that is stored only when the label runs.
 * A switch can jump to `goto L` before `L:` has executed, so the mark
 * cannot live in an uninitialized stack slot. The key is the address of
 * that slot; missing keys are not visited yet. */
static __thread struct filc_lab {
    void *key;
    int mark;
} *filc_labs;
static __thread int filc_nlabs, filc_labcap;

void filc_label_set(void *key)
{
    int i;
    struct filc_lab *p;
    if (!key)
        return;
    for (i = 0; i < filc_nlabs; i++) {
        if (filc_labs[i].key == key) {
            filc_labs[i].mark = track_n;
            return;
        }
    }
    if (filc_nlabs >= filc_labcap) {
        int nc = filc_labcap ? filc_labcap * 2 : 32;
        p = (struct filc_lab *)realloc(filc_labs, (size_t)nc * sizeof(*p));
        if (!p)
            filc_panic("out of memory");
        filc_labs = p;
        filc_labcap = nc;
    }
    filc_labs[filc_nlabs].key = key;
    filc_labs[filc_nlabs].mark = track_n;
    filc_nlabs++;
}

void filc_untrack_to(void *mark);

void filc_label_untrack(void *key)
{
    int i;
    if (!key)
        return;
    for (i = 0; i < filc_nlabs; i++) {
        if (filc_labs[i].key == key) {
            filc_untrack_to((void *)(uintptr_t)filc_labs[i].mark);
            return;
        }
    }
}

/* Drop marks whose slot is in this frame or a deeper one. The caller's
 * frame pointer is above those slots. */
void filc_label_clear(void)
{
    char *fp = (char *)__builtin_frame_address(1);
    int i = 0;
    while (i < filc_nlabs) {
        if ((char *)filc_labs[i].key < fp) {
            filc_labs[i] = filc_labs[--filc_nlabs];
            continue;
        }
        i++;
    }
}

/* A label records the track depth at which it last ran. A goto to an
 * earlier label drops objects tracked after that earlier label, so a
 * later label's saved depth can sit above track_n. That depth is already
 * passed: clamp it. A depth above track_n must not drop every object. */
static void filc_clamp_lab_marks(void)
{
    int i;
    for (i = 0; i < filc_nlabs; i++) {
        if (filc_labs[i].mark > track_n)
            filc_labs[i].mark = track_n;
    }
}

void filc_untrack_to(void *mark)
{
    int m = (int)(uintptr_t)mark;
    /* m == 0 drops everything tracked so far. A negative or a depth
     * above the stack is a stale label, not a request to do that. */
    if (m < 0)
        return;
    if (m >= track_n) {
        if (filc_nlabs)
            filc_clamp_lab_marks();
        return;
    }
    while (track_n > m) {
        void *lower = track_stk[--track_n];
        filc_track_del(lower);
        filc_uncover(lower);
    }
    filc_clamp_lab_marks();
}

/* pthread_exit and cancellation skip the epilogues that drop stack
 * objects. A later thread can reuse those addresses. */
static void filc_drop_thread_state(filc_thr *t)
{
    int i;
    for (i = 0; i < track_n; i++) {
        void *lower = track_stk[i];
        filc_object *o;
        if (lower < t->stack_lo || lower >= t->stack_hi)
            continue;
        o = filc_lookup(lower);
        if (o && !(o->flags & (FILC_HEAP | FILC_FUNC)))
            filc_uncover(lower);
    }
    free(track_stk);
    free(track_set);
    free(filc_labs);
    free(filc_va_binds);
    track_stk = NULL;
    track_set = NULL;
    filc_labs = NULL;
    filc_va_binds = NULL;
    track_n = track_cap = 0;
    track_set_n = 0;
    track_low = 0;
    filc_nlabs = filc_labcap = 0;
    filc_va_nbinds = filc_va_bindcap = 0;
}

static char *filc_argv0;

/* Basename of argv[0], for err and getopt diagnostics. The caller
 * owns dst. n is the byte count of that buffer. */
void filc_prog_copy(char *dst, int n)
{
    const char *s;
    const char *base;
    int i;

    if (!dst || n <= 0)
        return;
    s = filc_argv0;
    if (!s) {
        dst[0] = 0;
        return;
    }
    base = s;
    for (i = 0; s[i]; i++)
        if (s[i] == '/')
            base = s + i + 1;
    i = 0;
    while (base[i] && i + 1 < n) {
        dst[i] = base[i];
        i++;
    }
    dst[i] = 0;
}

void *filc_enter_main(int argc, char **argv)
{
    void *lower;
    int i;
    if (!argv || argc < 0)
        return NULL;
    if (argc > 0)
        filc_argv0 = argv[0];
    lower = filc_cover(argv, (size_t)(argc + 1) * sizeof(char *), 0);
    for (i = 0; i < argc; i++) {
        char *s = argv[i];
        void *sl = NULL;
        if (s)
            sl = filc_cover(s, filc_raw_cstr(s) + 1, FILC_READONLY);
        filc_store_cap(lower, &argv[i], sl);
    }
    filc_store_cap(lower, &argv[argc], NULL);
    return lower;
}

static int filc_env_secure;
static unsigned long filc_page_sz = 4096;
static unsigned long filc_aux_type[40];
static unsigned long filc_aux_val[40];
static int filc_aux_n;

/* Pointer entries (program headers, the interpreter, platform
 * strings, random bytes, the executable name) stay out. The value
 * would be a raw address with no capability. */
static int filc_aux_int(unsigned long type)
{
    switch (type) {
    case 2: case 4: case 5: case 6: case 8: case 10:
    case 11: case 12: case 13: case 14: case 16: case 17:
    case 18: case 19: case 20: case 21: case 23: case 26:
    case 27: case 28: case 29: case 30: case 34: case 35:
    case 36: case 37: case 40: case 41: case 42: case 43:
    case 44: case 45: case 46: case 47: case 51:
        return 1;
    default:
        return 0;
    }
}

static void filc_aux_store(unsigned long type, unsigned long val)
{
    int i;

    if (!filc_aux_int(type))
        return;
    for (i = 0; i < filc_aux_n; i++) {
        if (filc_aux_type[i] == type) {
            filc_aux_val[i] = val;
            return;
        }
    }
    if (filc_aux_n >= 40)
        return;
    filc_aux_type[filc_aux_n] = type;
    filc_aux_val[filc_aux_n] = val;
    filc_aux_n++;
}

void *filc_enter_envp(char **envp)
{
    void *lower;
    int i, n;
    unsigned long *av;
    int k;
    if (!envp)
        return NULL;
    n = 0;
    while (envp[n])
        n++;
    lower = filc_cover(envp, (size_t)(n + 1) * sizeof(char *), 0);
    for (i = 0; i < n; i++) {
        char *s = envp[i];
        void *sl = filc_cover(s, filc_raw_cstr(s) + 1, FILC_READONLY);
        filc_store_cap(lower, &envp[i], sl);
    }
    filc_store_cap(lower, &envp[n], NULL);
    /* The kernel lays auxv out as type/value pairs just after envp's NULL.
     * AT_PAGESZ is 6. AT_SECURE is 23. A normal process stores 0.
     * Keep scanning after AT_SECURE so a later page-size record is kept. */
    av = (unsigned long *)(envp + n + 1);
    for (k = 0; k < 80; k++) {
        unsigned long type = av[0];
        unsigned long val = av[1];
        if (type == 0)
            break;
        if (type == 23)
            filc_env_secure = val != 0;
        if (type == 6 && val && (val & (val - 1)) == 0)
            filc_page_sz = val;
        filc_aux_store(type, val);
        av += 2;
    }
    return lower;
}

/* Walk the arrays the linker defined. A missing section has start
 * and end at the same address, so the loop runs nothing. A void
 * constructor ignores argc, argv, and envp. The frame still carries
 * those two pointers for a constructor that names them. */
extern void (*__preinit_array_start[])(int, char **, char **);
extern void (*__preinit_array_end[])(int, char **, char **);
extern void (*__init_array_start[])(int, char **, char **);
extern void (*__init_array_end[])(int, char **, char **);
extern void (*__fini_array_start[])(void);
extern void (*__fini_array_end[])(void);

static int filc_init_ran;
static char **filc_env_ptr;
static void *filc_env_lower;
static void (*filc_atex[32])(void);
static int filc_nate;
static void (*filc_on_fn[32])(int, void *);
static void *filc_on_arg[32];
static int filc_on_n;
static int filc_exit_status;

void filc_run_init(int argc, char **argv, char **envp)
{
    typedef void (*fn_t)(int, char **, char **);
    fn_t *start, *end, *p;
    void *al, *el;
    int which;

    if (filc_init_ran)
        return;
    filc_init_ran = 1;
    filc_apply_inits();
    al = NULL;
    el = NULL;
    if (argv && argc >= 0)
        al = filc_enter_main(argc, argv);
    if (envp)
        el = filc_enter_envp(envp);
    filc_env_ptr = envp;
    filc_env_lower = el;
    for (which = 0; which < 2; which++) {
        if (which == 0) {
            start = __preinit_array_start;
            end = __preinit_array_end;
        } else {
            start = __init_array_start;
            end = __init_array_end;
        }
        if (!start || !end)
            continue;
        for (p = start; p != end; p++) {
            fn_t fn = *p;
            if (!fn)
                continue;
            filc_call_push();
            filc_call_set(0, al);
            filc_call_set(1, el);
            fn(argc, argv, envp);
            filc_call_pop();
        }
    }
}

char **filc_env_block(void)
{
    filc_set_ret(filc_env_ptr ? filc_env_lower : 0);
    return filc_env_ptr;
}

char *filc_env_lookup(const char *name)
{
    char **e = filc_env_ptr;
    int i;

    if (!e || !filc_env_lower || !name) {
        filc_set_ret(0);
        return 0;
    }
    for (i = 0;; i++) {
        char *s = e[i];
        char *p;
        const char *n;
        void *sl;

        if (!s)
            break;
        sl = filc_load_cap(filc_env_lower, &e[i]);
        n = name;
        p = s;
        while (*n && *n != '=' && *p == *n) {
            n++;
            p++;
        }
        if (*n == 0 && *p == '=') {
            filc_set_ret(sl);
            return p + 1;
        }
    }
    filc_set_ret(0);
    return 0;
}

int filc_env_is_secure(void)
{
    return filc_env_secure;
}

unsigned long filc_page_size(void)
{
    unsigned long p = filc_page_sz;

    if (!p || (p & (p - 1)))
        return 4096;
    return p;
}

int filc_aux_has(unsigned long type)
{
    int i;

    for (i = 0; i < filc_aux_n; i++)
        if (filc_aux_type[i] == type)
            return 1;
    return 0;
}

unsigned long filc_aux_get(unsigned long type)
{
    int i;

    for (i = 0; i < filc_aux_n; i++)
        if (filc_aux_type[i] == type)
            return filc_aux_val[i];
    return 0;
}

static unsigned long filc_env_len(char **e)
{
    unsigned long n = 0;

    if (!e)
        return 0;
    while (e[n])
        n++;
    return n;
}

static int filc_env_match(const char *entry, const char *name)
{
    const char *n = name;
    const char *p = entry;

    if (!entry)
        return 0;
    while (*n && *n != '=' && *p == *n) {
        n++;
        p++;
    }
    if (*n && *n != '=')
        return 0;
    return *p == '=';
}

static int filc_env_bad(const char *name)
{
    const char *p;

    if (!name || !*name)
        return 1;
    for (p = name; *p; p++) {
        if (*p == '=')
            return 1;
    }
    return 0;
}

static long filc_env_at(const char *name)
{
    unsigned long i, n;
    char **e = filc_env_ptr;

    n = filc_env_len(e);
    for (i = 0; i < n; i++) {
        if (filc_env_match(e[i], name))
            return (long)i;
    }
    return -1;
}

static void filc_env_replace(unsigned long idx, char *item, void *item_lower)
{
    filc_env_ptr[idx] = item;
    filc_store_cap(filc_env_lower, &filc_env_ptr[idx], item_lower);
}

static int filc_env_grow(char *item, void *item_lower)
{
    char **e = filc_env_ptr;
    void *el = filc_env_lower;
    unsigned long n, i;
    char **nb;

    n = filc_env_len(e);
    if (n > (unsigned long)-1 / sizeof(char *) - 2) {
        *__errno_location() = 12;
        return -1;
    }
    nb = filc_malloc((n + 2) * sizeof(char *));
    if (!nb) {
        *__errno_location() = 12;
        return -1;
    }
    for (i = 0; i < n; i++) {
        void *sl = 0;

        nb[i] = e[i];
        if (el)
            sl = filc_load_cap(el, &e[i]);
        filc_store_cap(nb, &nb[i], sl);
    }
    nb[n] = item;
    filc_store_cap(nb, &nb[n], item_lower);
    nb[n + 1] = 0;
    filc_store_cap(nb, &nb[n + 1], 0);
    filc_env_ptr = nb;
    filc_env_lower = nb;
    return 0;
}

static char *filc_env_make(const char *name, const char *value)
{
    unsigned long nl = 0, vl = 0, i;
    char *s;

    while (name[nl])
        nl++;
    while (value[vl])
        vl++;
    if (nl > (unsigned long)-1 - vl - 2)
        return 0;
    s = filc_malloc(nl + vl + 2);
    if (!s)
        return 0;
    for (i = 0; i < nl; i++)
        s[i] = name[i];
    s[nl] = '=';
    for (i = 0; i < vl; i++)
        s[nl + 1 + i] = value[i];
    s[nl + vl + 1] = 0;
    return s;
}

int filc_env_set(const char *name, const char *value, int overwrite)
{
    long at;
    char *s;

    if (filc_env_bad(name)) {
        *__errno_location() = 22;
        return -1;
    }
    at = filc_env_at(name);
    if (at >= 0 && !overwrite)
        return 0;
    s = filc_env_make(name, value);
    if (!s) {
        *__errno_location() = 12;
        return -1;
    }
    if (at >= 0) {
        filc_env_replace((unsigned long)at, s, s);
        return 0;
    }
    return filc_env_grow(s, s);
}

int filc_env_unset(const char *name)
{
    char **e;
    void *el;
    unsigned long n, r, w;

    if (filc_env_bad(name)) {
        *__errno_location() = 22;
        return -1;
    }
    e = filc_env_ptr;
    el = filc_env_lower;
    if (!e || !el)
        return 0;
    n = filc_env_len(e);
    w = 0;
    for (r = 0; r < n; r++) {
        void *sl;

        if (filc_env_match(e[r], name))
            continue;
        if (w != r) {
            sl = filc_load_cap(el, &e[r]);
            e[w] = e[r];
            filc_store_cap(el, &e[w], sl);
        }
        w++;
    }
    if (w != n) {
        e[w] = 0;
        filc_store_cap(el, &e[w], 0);
    }
    return 0;
}

int filc_env_clear(void)
{
    if (!filc_env_ptr || !filc_env_lower)
        return 0;
    filc_env_ptr[0] = 0;
    filc_store_cap(filc_env_lower, &filc_env_ptr[0], 0);
    return 0;
}

/* putenv keeps the caller's bytes. The pointer is the start of that object. */
int filc_env_put(char *string)
{
    const char *p;
    long at;

    if (!string) {
        *__errno_location() = 22;
        return -1;
    }
    p = string;
    while (*p && *p != '=')
        p++;
    if (*p != '=')
        return filc_env_unset(string);
    if (p == string) {
        *__errno_location() = 22;
        return -1;
    }
    at = filc_env_at(string);
    if (at >= 0) {
        filc_env_replace((unsigned long)at, string, string);
        return 0;
    }
    return filc_env_grow(string, string);
}

int filc_atexit_add(void (*fn)(void))
{
    if (!fn || filc_nate >= 32)
        return -1;
    filc_atex[filc_nate++] = fn;
    return 0;
}

void filc_note_exit(int code)
{
    filc_exit_status = code;
}

int filc_on_exit_add(void (*fn)(int, void *), void *arg)
{
    if (!fn || filc_on_n >= 32)
        return -1;
    filc_on_fn[filc_on_n] = fn;
    filc_on_arg[filc_on_n] = arg;
    filc_on_n++;
    return 0;
}

/* call_depth includes this call. The resume site is the caller's
 * filc_call_pop, which drops the setjmp frame, so save one less. */
void filc_jmp_save(void *env)
{
    unsigned long *p = env;
    int depth = call_depth - 1;

    if (depth < 0)
        depth = 0;
    p[8] = (unsigned long)track_n;
    p[9] = (unsigned long)depth;
}

void filc_jmp_restore(void *env)
{
    unsigned long *p = env;
    unsigned long depth = p[9];

    filc_untrack_to((void *)(uintptr_t)p[8]);
    if (depth > FILC_MAX_DEPTH)
        depth = FILC_MAX_DEPTH;
    call_depth = (int)depth;
}

/* Reverse .fini_array. exit calls this. The flag is set first so a
 * destructor that calls exit does not walk the array again. */
static int filc_fini_ran;

void filc_run_fini(void)
{
    typedef void (*fn_t)(void);
    fn_t *p;

    if (filc_fini_ran)
        return;
    filc_fini_ran = 1;
    while (filc_on_n > 0) {
        int i = --filc_on_n;
        void (*fn)(int, void *) = filc_on_fn[i];
        void *arg = filc_on_arg[i];

        if (fn)
            fn(filc_exit_status, arg);
    }
    while (filc_nate > 0) {
        void (*fn)(void) = filc_atex[--filc_nate];
        if (fn)
            fn();
    }
    if (!__fini_array_start || !__fini_array_end)
        return;
    p = __fini_array_end;
    while (p != __fini_array_start) {
        fn_t fn;
        p--;
        fn = *p;
        if (fn)
            fn();
    }
}

/* Drop tracked stack objects whose payload is below the caller's stack
 * pointer. Used at labels, after the stack pointer has been restored.
 * x86_64: call; push rbp; mov rbp, rsp makes the caller's SP equal FP+16.
 * Heap and function objects are not tracked. */
void filc_untrack_below(void)
{
    void *fp = __builtin_frame_address(0);
    char *limit;
    uintptr_t low;
    int i = 0;
#ifdef __x86_64__
    limit = (char *)fp + 16;
#else
    limit = (char *)fp;
#endif
    if (track_n == 0 || track_low >= (uintptr_t)limit) {
        if (filc_nlabs)
            filc_clamp_lab_marks();
        return;
    }
    low = (uintptr_t)-1;
    while (i < track_n) {
        void *lower = track_stk[i];
        filc_object *o;
        int drop = 0;
        /* The lower is the payload address. */
        if ((char *)lower >= limit) {
            if ((uintptr_t)lower < low)
                low = (uintptr_t)lower;
            i++;
            continue;
        }
        filc_lock();
        o = filc_lookup(lower);
        if (o && !(o->flags & (FILC_HEAP | FILC_FUNC))
            && (char *)o->payload < limit)
            drop = 1;
        filc_unlock();
        if (!drop) {
            if ((uintptr_t)lower < low)
                low = (uintptr_t)lower;
            i++;
            continue;
        }
        filc_uncover(lower);
        filc_track_del(lower);
        track_stk[i] = track_stk[--track_n];
    }
    track_low = low;
    /* A dropped entry can leave a label depth above the new track_n. */
    filc_clamp_lab_marks();
}

#define FILC_MAX_JMP 96
static struct {
    void *buf;
    int mark;
} filc_jmps[FILC_MAX_JMP];
static int filc_njmp;

void filc_setjmp_anchor(void *lower, void *ptr, int kind)
{
    size_t sz;
    int i;
    sz = kind ? sizeof(sigjmp_buf) : sizeof(jmp_buf);
    filc_check(lower, ptr, sz, 1);
    filc_lock();
    for (i = 0; i < filc_njmp; i++) {
        if (filc_jmps[i].buf == ptr) {
            filc_jmps[i].mark = track_n;
            filc_unlock();
            return;
        }
    }
    if (filc_njmp >= FILC_MAX_JMP) {
        filc_unlock();
        filc_panic("too many setjmp");
    }
    filc_jmps[filc_njmp].buf = ptr;
    filc_jmps[filc_njmp].mark = track_n;
    filc_njmp++;
    filc_unlock();
}

typedef void (*filc_lj_fn)(void *, int);
static filc_lj_fn real_longjmp, real__longjmp, real_siglongjmp;

static void filc_do_longjmp(filc_lj_fn real, void *buf, int val, const char *what)
{
    int i, mark = -1;
    filc_lock();
    for (i = 0; i < filc_njmp; i++) {
        if (filc_jmps[i].buf == buf) {
            mark = filc_jmps[i].mark;
            break;
        }
    }
    filc_unlock();
    if (mark >= 0)
        filc_untrack_to((void *)(uintptr_t)mark);
    if (!real)
        filc_panic(what);
    real(buf, val);
}

void filc_longjmp(void *buf, int val)
{
    filc_do_longjmp(real_longjmp, buf, val, "longjmp");
}

void filc__longjmp(void *buf, int val)
{
    filc_do_longjmp(real__longjmp, buf, val, "_longjmp");
}

void filc_siglongjmp(void *buf, int val)
{
    filc_do_longjmp(real_siglongjmp, buf, val, "siglongjmp");
}

/* Pointer store: aux word and integer bits under one lock. An 8-byte
 * slot must lie entirely inside the object; aux_index alone allows a
 * pointer that hangs off a short tail. */
void filc_store_ptr(void *obj_lower, void *addr, void *val_lower, uintptr_t intval)
{
    filc_object *o;
    uintptr_t a, lo, hi;
    size_t idx;
    if (!filc_inits_done)
        filc_apply_inits();
    filc_lock();
    o = filc_need(obj_lower, "bad capability");
    if (o->flags & FILC_READONLY) {
        filc_unlock();
        filc_panic("write to read-only");
    }
    a = (uintptr_t)addr;
    lo = (uintptr_t)o->payload;
    hi = lo + o->size;
    if (a & (sizeof(void *) - 1)) {
        filc_unlock();
        filc_panic("unaligned pointer");
    }
    if (a < lo || a > hi || sizeof(void *) > (size_t)(hi - a)) {
        filc_unlock();
        filc_panic("out of bounds");
    }
    idx = (size_t)((a - lo) / sizeof(void *));
    if (val_lower || o->aux) {
        uintptr_t *aux = filc_ensure_aux(o);
        aux[idx] = (uintptr_t)val_lower;
    }
    *(uintptr_t *)addr = intval;
    filc_unlock();
}

/* The caller holds filc_mu. A failure unlocks before it panics. */
static void filc_ptr_idx(filc_object *o, void *addr, size_t *idx)
{
    uintptr_t a, lo, hi;
    a = (uintptr_t)addr;
    lo = (uintptr_t)o->payload;
    hi = lo + o->size;
    if (a & (sizeof(void *) - 1)) {
        filc_unlock();
        filc_panic("unaligned pointer");
    }
    if (a < lo || a > hi || sizeof(void *) > (size_t)(hi - a)) {
        filc_unlock();
        filc_panic("out of bounds");
    }
    *idx = (size_t)((a - lo) / sizeof(void *));
}

static void filc_reject_ro(filc_object *o)
{
    if (o->flags & FILC_READONLY) {
        filc_unlock();
        filc_panic("write to read-only");
    }
}

/* Mutex atomicity for a pointer slot. Not a CPU wait-free atomic.
 * The loaded capability is published in filc_ret_cap. */
void *filc_atomic_load(void *lower, void *addr)
{
    filc_object *o;
    size_t idx;
    uintptr_t val;
    filc_lock();
    o = filc_need(lower, "bad capability");
    filc_ptr_idx(o, addr, &idx);
    val = *(uintptr_t *)addr;
    filc_ret_cap = o->aux ? (void *)o->aux[idx] : NULL;
    filc_unlock();
    return (void *)val;
}

void *filc_atomic_xchg(void *lower, void *addr, void *val_lower, uintptr_t intval)
{
    filc_object *o;
    size_t idx;
    uintptr_t old;
    void *old_cap;
    filc_lock();
    o = filc_need(lower, "bad capability");
    filc_reject_ro(o);
    filc_ptr_idx(o, addr, &idx);
    old_cap = o->aux ? (void *)o->aux[idx] : NULL;
    old = *(uintptr_t *)addr;
    if (val_lower || o->aux) {
        uintptr_t *aux = filc_ensure_aux(o);
        aux[idx] = (uintptr_t)val_lower;
    }
    *(uintptr_t *)addr = intval;
    filc_ret_cap = old_cap;
    filc_unlock();
    return (void *)old;
}

/* Compare the integer bits only. On mismatch, *exp_ptr receives the
 * current integer and its capability. */
int filc_atomic_cmpxchg(void *obj_lower, void *addr, void *exp_lower,
                        void *exp_ptr, void *des_lower, uintptr_t desired)
{
    filc_object *o, *e;
    size_t idx, eidx;
    uintptr_t cur, expv;
    void *cur_cap;
    filc_lock();
    o = filc_need(obj_lower, "bad capability");
    filc_ptr_idx(o, addr, &idx);
    e = filc_need(exp_lower, "bad capability");
    filc_ptr_idx(e, exp_ptr, &eidx);
    cur = *(uintptr_t *)addr;
    expv = *(uintptr_t *)exp_ptr;
    cur_cap = o->aux ? (void *)o->aux[idx] : NULL;
    if (cur == expv) {
        filc_reject_ro(o);
        if (des_lower || o->aux) {
            uintptr_t *aux = filc_ensure_aux(o);
            aux[idx] = (uintptr_t)des_lower;
        }
        *(uintptr_t *)addr = desired;
        filc_unlock();
        return 1;
    }
    filc_reject_ro(e);
    if (cur_cap || e->aux) {
        uintptr_t *aux = filc_ensure_aux(e);
        aux[eidx] = (uintptr_t)cur_cap;
    }
    *(uintptr_t *)exp_ptr = cur;
    filc_unlock();
    return 0;
}

void filc_va_cursor(int idx)
{
    if (call_depth <= 0)
        filc_panic("no call frame");
    if (idx < 0)
        idx = 0;
    if (idx > FILC_MAX_PTR_ARGS)
        idx = FILC_MAX_PTR_ARGS;
    call_va_idx[call_depth - 1] = idx;
    call_va_own[call_depth - 1] = 1;
}

static void *filc_take_save(void *save);

static void *filc_va_take_at(int depth)
{
    int idx;
    void *cap;

    if (depth < 0 || depth >= call_depth)
        return NULL;
    idx = call_va_idx[depth];
    if (idx < 0 || idx >= FILC_MAX_PTR_ARGS)
        return NULL;
    cap = filc_call_cap(depth, idx);
    call_va_idx[depth] = idx + 1;
    return cap;
}

/* lower/ap describe the 24-byte list being consumed. A v* function is
 * not variadic, so its own cursor is the wrong frame. reg_save_area
 * (offset 16) selects the bind va_start recorded for this list.
 * The deepest live bind is not that list: a helper that already
 * returned reused the depth, and a nested va_start is a different list. */
void *filc_va_take(void *lower, void *ap)
{
    int cur;
    char *save;

    if (call_depth <= 0)
        return NULL;
    cur = call_depth - 1;
    if (call_va_own[cur])
        return filc_va_take_at(cur);
    if (!ap)
        return NULL;
    filc_check(lower, (char *)ap + 16, sizeof(void *), 0);
    save = *(char **)((char *)ap + 16);
    return filc_take_save(save);
}

/* Next variadic pointer capability, without consuming it. */
void *filc_va_peek(void *lower, void *ap)
{
    int cur, i, depth, idx;
    char *save;

    if (call_depth <= 0)
        return NULL;
    cur = call_depth - 1;
    if (call_va_own[cur]) {
        idx = call_va_idx[cur];
        if (idx < 0 || idx >= FILC_MAX_PTR_ARGS)
            return NULL;
        return filc_call_cap(cur, idx);
    }
    if (!ap)
        return NULL;
    filc_check(lower, (char *)ap + 16, sizeof(void *), 0);
    save = *(char **)((char *)ap + 16);
    if (!save)
        return NULL;
    for (i = 0; i < filc_va_nbinds; i++) {
        if (filc_va_binds[i].save != save)
            continue;
        depth = filc_va_binds[i].depth;
        if (depth < 0 || depth >= call_depth || !call_va_own[depth])
            return NULL;
        idx = call_va_idx[depth];
        if (idx < 0 || idx >= FILC_MAX_PTR_ARGS)
            return NULL;
        return filc_call_cap(depth, idx);
    }
    return NULL;
}

/* 1 if val lies inside the object named by cap. */
int filc_cap_contains(void *cap, unsigned long val)
{
    filc_object *o;
    uintptr_t lo;

    if (!cap)
        return 0;
    filc_lock();
    o = filc_lookup(cap);
    if (!o || !o->payload) {
        filc_unlock();
        return 0;
    }
    lo = (uintptr_t)o->payload;
    if ((uintptr_t)val >= lo && (uintptr_t)val - lo < o->size) {
        filc_unlock();
        return 1;
    }
    filc_unlock();
    return 0;
}

/* 1 if the compiler should install variadic caps.
 * 0 means a stack copy already carries aux; do not take.
 * A zero-size object is the overflow cursor from filc_va_start: grow
 * it to this slot. A larger object is the register save area, whose
 * base slot still needs caps. Do not cover a second object there. */
int filc_va_prepare(void *ptr, size_t size)
{
    filc_object *o;
    if (!ptr)
        filc_panic("null capability");
    filc_lock();
    o = filc_lookup(ptr);
    filc_unlock();
    if (o && o->size == 0) {
        filc_cover(ptr, size, 0);
        return 1;
    }
    if (o && o->size <= size)
        return 0;
    if (!o) {
        filc_cover(ptr, size, 0);
        filc_track(ptr);
    }
    return 1;
}

/* x86_64 SysV register save area: 6 integer regs * 8 + 8 xmm * 16.
 * The prologue builds it at rbp-200. Offsets in the 24-byte template:
 * overflow_arg_area at 8, reg_save_area at 16. */
#define FILC_VA_SAVE 176

/* The variadic frame owns the pointer caps. A later vsscanf may run
 * in a wrapper, so remember that frame by the save-area address the
 * va_list still holds. call_va_idx of that frame stays the cursor
 * va_arg already uses.
 * The compiler pushes a cap frame for this call, and that frame is
 * not the owner (filc_va_cursor ran in the variadic function). Bind
 * the nearest owner, which is that function. */
static void filc_va_bind(void *save)
{
    int depth, i;
    struct filc_va_bind *p;
    if (!save)
        return;
    depth = -1;
    for (i = call_depth - 1; i >= 0; i--) {
        if (call_va_own[i]) {
            depth = i;
            break;
        }
    }
    if (depth < 0)
        return;
    i = 0;
    while (i < filc_va_nbinds) {
        if (filc_va_binds[i].depth >= call_depth) {
            filc_va_binds[i] = filc_va_binds[--filc_va_nbinds];
            continue;
        }
        i++;
    }
    for (i = 0; i < filc_va_nbinds; i++) {
        if (filc_va_binds[i].save == save) {
            filc_va_binds[i].depth = depth;
            return;
        }
    }
    if (filc_va_nbinds >= filc_va_bindcap) {
        int nc = filc_va_bindcap ? filc_va_bindcap * 2 : 16;
        p = (struct filc_va_bind *)realloc(filc_va_binds,
            (size_t)nc * sizeof(*p));
        if (!p)
            filc_panic("out of memory");
        filc_va_binds = p;
        filc_va_bindcap = nc;
    }
    filc_va_binds[filc_va_nbinds].save = save;
    filc_va_binds[filc_va_nbinds].depth = depth;
    filc_va_nbinds++;
}

static void *filc_take_save(void *save)
{
    int i, depth, idx;
    if (!save)
        return NULL;
    for (i = 0; i < filc_va_nbinds; i++) {
        if (filc_va_binds[i].save != save)
            continue;
        depth = filc_va_binds[i].depth;
        /* A reused depth belongs to whatever was pushed next. Only the
         * variadic frame that va_start bound still owns these caps. */
        if (depth < 0 || depth >= call_depth || !call_va_own[depth])
            return NULL;
        idx = call_va_idx[depth];
        if (idx < 0 || idx >= FILC_MAX_PTR_ARGS)
            return NULL;
        call_va_idx[depth] = idx + 1;
        return filc_call_cap(depth, idx);
    }
    return NULL;
}

/* Copy the 24-byte SysV va_list template from the caller's frame.
 * The variadic prologue stores it at rbp-24. reg_save_area becomes a
 * real capability so an instrumented __va_arg can walk it. The overflow
 * area has no stored length. Covering a span would grow an argument
 * object that already starts there, or run into the caller's frame.
 * A missing object gets a zero-size cursor; filc_va_prepare grows the
 * first slot. __va_arg advances that cursor and does not dereference it. */
void filc_va_start(void *lower, void *ap)
{
    char *src = (char *)__builtin_frame_address(1) - 24;
    char *save, *ov;
    filc_object *o;
    filc_check(lower, ap, 24, 1);
    memcpy(ap, src, 24);
    save = *(char **)((char *)ap + 16);
    if (save) {
        filc_cover(save, FILC_VA_SAVE, 0);
        filc_track(save);
        filc_store_ptr(lower, (char *)ap + 16, save, (uintptr_t)save);
        filc_va_bind(save);
    }
    ov = *(char **)((char *)ap + 8);
    if (!ov)
        return;
    filc_lock();
    o = filc_lookup(ov);
    filc_unlock();
    if (!o) {
        filc_cover(ov, 0, 0);
        filc_track(ov);
    }
    filc_store_ptr(lower, (char *)ap + 8, ov, (uintptr_t)ov);
}

