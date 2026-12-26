/* Included by filc_rt.c. Checked mmap, qsort, bsearch, case compares,
 * and stat. */

/* Cover the mapping. MAP_FAILED and NULL are not objects. The mapping
 * is not tracked: it outlives the frame. No PROT_WRITE is read-only,
 * including PROT_NONE, whose reads the kernel may still fault. */
void *filc_mmap(void *addr, size_t length, int prot, int flags, int fd,
    off_t offset)
{
    void *p;
    unsigned fl;
    p = mmap(addr, length, prot, flags, fd, offset);
    if (p == MAP_FAILED || !p)
        return p;
    fl = (prot & PROT_WRITE) ? 0 : FILC_READONLY;
    filc_cover(p, length, fl);
    return p;
}

/* The address and length must be the whole object. A prefix is rejected
 * rather than splitting it. A failed syscall leaves the object in place. */
int filc_munmap(void *lower, void *addr, size_t length)
{
    filc_object *o;
    int r;
    if (!filc_inits_done)
        filc_apply_inits();
    filc_lock();
    o = filc_need(lower, "bad capability");
    if (o->payload != addr || o->size != length) {
        filc_unlock();
        filc_panic("out of bounds");
    }
    filc_unlock();
    r = munmap(addr, length);
    if (r == 0)
        filc_uncover(lower);
    return r;
}

/* Same whole-object rule. Dropping PROT_WRITE marks the object
 * read-only. Adding PROT_WRITE does not clear that bit. */
int filc_mprotect(void *lower, void *addr, size_t length, int prot)
{
    filc_object *o;
    int r;
    if (!filc_inits_done)
        filc_apply_inits();
    filc_lock();
    o = filc_need(lower, "bad capability");
    if (o->payload != addr || o->size != length) {
        filc_unlock();
        filc_panic("out of bounds");
    }
    filc_unlock();
    r = mprotect(addr, length, prot);
    if (r == 0 && !(prot & PROT_WRITE)) {
        filc_lock();
        o = filc_lookup(lower);
        if (o && !(o->flags & FILC_FREE))
            o->flags |= FILC_READONLY;
        filc_unlock();
    }
    return r;
}

/* Freestanding mmap publishes the mapping. MAP_FAILED is not an object.
 * FILC_MAP marks the bytes so a later munmap can refuse a stack object. */
void *filc_map_publish(void *p, size_t length, int prot)
{
    unsigned fl;

    if (!p || p == (void *)-1) {
        filc_set_ret(0);
        return p;
    }
    fl = (prot & PROT_WRITE) ? FILC_MAP : (FILC_MAP | FILC_READONLY);
    filc_cover(p, length, fl);
    filc_set_ret(p);
    return p;
}

/* The address and length must be the whole mapping. A prefix panics
 * instead of asking the kernel, which would round to the page. */
static void filc_map_whole(void *addr, size_t length)
{
    filc_object *o;

    if (!filc_inits_done)
        filc_apply_inits();
    filc_lock();
    o = filc_lookup(addr);
    if (!o || o->payload != addr || o->size != length
        || !(o->flags & FILC_MAP)) {
        filc_unlock();
        filc_panic("out of bounds");
    }
    filc_unlock();
}

int filc_unmap_map(void *addr, size_t length)
{
    long r;

    if (!addr)
        filc_panic("null capability");
    filc_map_whole(addr, length);
    r = filc_syscall(11, (long)addr, (long)length, 0, 0, 0, 0);
    if (r < 0) {
        errno = (int)-r;
        return -1;
    }
    filc_uncover(addr);
    return 0;
}

int filc_protect_map(void *addr, size_t length, int prot)
{
    filc_object *o;
    long r;

    if (!addr)
        filc_panic("null capability");
    filc_map_whole(addr, length);
    r = filc_syscall(10, (long)addr, (long)length, prot, 0, 0, 0);
    if (r < 0) {
        errno = (int)-r;
        return -1;
    }
    if (!(prot & PROT_WRITE)) {
        filc_lock();
        o = filc_lookup(addr);
        if (o && !(o->flags & FILC_FREE))
            o->flags |= FILC_READONLY;
        filc_unlock();
    }
    return 0;
}

/* qsort must not be the libc function: a byte swap leaves aux in the
 * old slots. This heapsort moves those slots with filc_memmove. The
 * GC in this file still calls libc qsort by name. */
#define FILC_SORT_MAX 8
typedef int (*filc_cmp_fn)(const void *, const void *);
struct filc_sort_frame {
    void *base_lower;
    void *key_lower;
    filc_cmp_fn cmp;
};
static __thread struct filc_sort_frame filc_sort_stk[FILC_SORT_MAX];
static __thread int filc_sort_depth;

/* Which object contains p. Caller holds the lock. A miss is a null
 * cap, not a panic: filc_need would abort without unlocking. */
static void *filc_ptr_in(void *lower, uintptr_t a)
{
    filc_object *o;
    uintptr_t lo, hi;
    if (!lower)
        return NULL;
    o = filc_lookup(lower);
    if (!o || (o->flags & FILC_FREE) || !o->size)
        return NULL;
    lo = (uintptr_t)o->payload;
    hi = lo + o->size;
    if (a < lo || a >= hi)
        return NULL;
    return lower;
}

static void *filc_sort_cap(const void *p)
{
    struct filc_sort_frame *f;
    void *cap;
    if (filc_sort_depth <= 0)
        return NULL;
    f = &filc_sort_stk[filc_sort_depth - 1];
    filc_lock();
    cap = filc_ptr_in(f->base_lower, (uintptr_t)p);
    if (!cap)
        cap = filc_ptr_in(f->key_lower, (uintptr_t)p);
    filc_unlock();
    return cap;
}

static int filc_sort_thunk(const void *a, const void *b)
{
    struct filc_sort_frame *f;
    void *la, *lb;
    int r;
    f = &filc_sort_stk[filc_sort_depth - 1];
    la = filc_sort_cap(a);
    lb = filc_sort_cap(b);
    filc_call_push();
    filc_call_set(0, la);
    filc_call_set(1, lb);
    r = f->cmp(a, b);
    filc_call_pop();
    return r;
}

static void filc_sort_enter(void *base_lower, void *key_lower, filc_cmp_fn cmp)
{
    struct filc_sort_frame *f;
    if (filc_sort_depth >= FILC_SORT_MAX)
        filc_panic("too many qsort");
    f = &filc_sort_stk[filc_sort_depth];
    f->base_lower = base_lower;
    f->key_lower = key_lower;
    f->cmp = cmp;
    filc_sort_depth++;
}

static void filc_sort_leave(void)
{
    if (filc_sort_depth > 0)
        filc_sort_depth--;
}

static void filc_elem_swap(void *bl, char *a, char *b, size_t size,
    void *tl, void *tmp)
{
    if (a == b)
        return;
    filc_memmove(tl, tmp, bl, a, size);
    filc_memmove(bl, a, bl, b, size);
    filc_memmove(bl, b, tl, tmp, size);
}

/* Max-heap sift. end is inclusive. end == 0 is a single element. */
static void filc_sift(void *bl, char *base, size_t root, size_t end,
    size_t size, void *tl, void *tmp)
{
    while (end >= 1 && root <= (end - 1) / 2) {
        size_t child = root * 2 + 1;
        size_t swap = root;
        if (filc_sort_thunk(base + swap * size, base + child * size) < 0)
            swap = child;
        if (child + 1 <= end &&
            filc_sort_thunk(base + swap * size, base + (child + 1) * size) < 0)
            swap = child + 1;
        if (swap == root)
            return;
        filc_elem_swap(bl, base + root * size, base + swap * size, size, tl, tmp);
        root = swap;
    }
}

static void filc_heapsort(void *bl, char *base, size_t n, size_t size,
    void *tl, void *tmp)
{
    size_t start, end;
    if (n < 2)
        return;
    start = (n - 2) / 2;
    for (;;) {
        filc_sift(bl, base, start, n - 1, size, tl, tmp);
        if (start == 0)
            break;
        start--;
    }
    end = n - 1;
    while (end > 0) {
        filc_elem_swap(bl, base, base + end * size, size, tl, tmp);
        end--;
        filc_sift(bl, base, 0, end, size, tl, tmp);
    }
}

void filc_qsort(void *bl, void *base, size_t nmemb, size_t size,
    void *cl, filc_cmp_fn compar)
{
    void *tmp;
    size_t nbytes;
    if (!nmemb || !size)
        return;
    nbytes = filc_io_bytes(size, nmemb);
    filc_check(bl, base, nbytes, 1);
    filc_check_func(cl, (void *)compar);
    tmp = malloc(size);
    if (!tmp)
        filc_panic("out of memory");
    filc_cover(tmp, size, 0);
    filc_sort_enter(bl, NULL, compar);
    filc_heapsort(bl, (char *)base, nmemb, size, tmp, tmp);
    filc_sort_leave();
    filc_uncover(tmp);
    free(tmp);
}

/* A hit is an interior pointer. The capability stays the array. */
void *filc_bsearch(void *kl, const void *key, void *bl, const void *base,
    size_t nmemb, size_t size, void *cl, filc_cmp_fn compar)
{
    void *r;
    size_t nbytes;
    if (!nmemb || !size) {
        filc_ret_cap = NULL;
        return NULL;
    }
    nbytes = filc_io_bytes(size, nmemb);
    filc_check(bl, (void *)base, nbytes, 0);
    filc_check(kl, (void *)key, size, 0);
    filc_check_func(cl, (void *)compar);
    filc_sort_enter(bl, kl, compar);
    r = bsearch(key, base, nmemb, size, filc_sort_thunk);
    filc_sort_leave();
    filc_ret_cap = r ? bl : NULL;
    return r;
}

int filc_strcasecmp(void *al, const char *a, void *bl, const char *b)
{
    filc_strlen(al, a);
    filc_strlen(bl, b);
    return strcasecmp(a, b);
}

int filc_strncasecmp(void *al, const char *a, void *bl, const char *b, size_t n)
{
    filc_strnlen(al, a, n);
    filc_strnlen(bl, b, n);
    return strncasecmp(a, b, n);
}

/* Locale stays opaque bits and is not a filc object. glibc's
 * strcasecmp_l dereferences the locale, so LC_GLOBAL_LOCALE is
 * the plain global-locale call instead. */
int filc_strcasecmp_l(void *al, const char *a, void *bl, const char *b,
    locale_t loc)
{
    filc_strlen(al, a);
    filc_strlen(bl, b);
    if (loc == LC_GLOBAL_LOCALE)
        return strcasecmp(a, b);
    return strcasecmp_l(a, b, loc);
}

int filc_strncasecmp_l(void *al, const char *a, void *bl, const char *b,
    size_t n, locale_t loc)
{
    filc_strnlen(al, a, n);
    filc_strnlen(bl, b, n);
    if (loc == LC_GLOBAL_LOCALE)
        return strncasecmp(a, b, n);
    return strncasecmp_l(a, b, n, loc);
}

/* A hit may be interior. The capability stays the haystack. */
char *filc_strcasestr(void *hl, const char *h, void *nl, const char *n)
{
    char *r;
    filc_strlen(hl, h);
    filc_strlen(nl, n);
    r = strcasestr(h, n);
    filc_ret_cap = r ? hl : NULL;
    return r;
}

/* An empty needle matches at the start and is not read. */
void *filc_memmem(void *hl, const void *hay, size_t hs, void *nl,
    const void *needle, size_t ns)
{
    void *r;
    filc_check(hl, (void *)hay, hs, 0);
    if (!ns) {
        filc_ret_cap = hl;
        return (void *)hay;
    }
    filc_check(nl, (void *)needle, ns, 0);
    r = memmem(hay, hs, needle, ns);
    filc_ret_cap = r ? hl : NULL;
    return r;
}

int filc_stat(void *pl, const char *path, void *bl, struct stat *buf)
{
    filc_strlen(pl, path);
    filc_check(bl, buf, sizeof(*buf), 1);
    return stat(path, buf);
}

int filc_lstat(void *pl, const char *path, void *bl, struct stat *buf)
{
    filc_strlen(pl, path);
    filc_check(bl, buf, sizeof(*buf), 1);
    return lstat(path, buf);
}

int filc_fstat(void *bl, int fd, struct stat *buf)
{
    filc_check(bl, buf, sizeof(*buf), 1);
    return fstat(fd, buf);
}

