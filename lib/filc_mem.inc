/* Included by filc_rt.c. Checked memcpy, memmove, memset, bcopy,
 * and strlen. Copies keep capabilities in the copied range. */

static void filc_copy_aux(void *dl, void *d, void *sl, void *s, size_t n)
{
    filc_object *od, *os;
    uintptr_t ds, ss, a, end;
    if (!n)
        return;
    od = filc_lookup(dl);
    os = filc_lookup(sl);
    if (!od || !os || !os->aux)
        return;
    ds = (uintptr_t)d;
    ss = (uintptr_t)s;
    end = ds + n;
    a = (ds + sizeof(void *) - 1) & ~(uintptr_t)(sizeof(void *) - 1);
    for (; a + sizeof(void *) <= end; a += sizeof(void *)) {
        uintptr_t src = ss + (a - ds);
        size_t di, si;
        if (src & (sizeof(void *) - 1))
            continue;
        if ((uintptr_t)os->payload > src)
            continue;
        si = (size_t)((src - (uintptr_t)os->payload) / sizeof(void *));
        if (si >= filc_naux(os))
            continue;
        di = (size_t)((a - (uintptr_t)od->payload) / sizeof(void *));
        if (di >= filc_naux(od))
            continue;
        filc_ensure_aux(od);
        od->aux[di] = os->aux[si];
    }
}

/* Find the live object that contains an interior address. Freestanding
 * memcpy is compiled with -filc, and a source call to filc_call_get
 * pushes a fresh frame, so that body cannot read the caller's lowers. */
static filc_object *filc_object_at(void *p)
{
    unsigned b;
    filc_object *o;
    uintptr_t a = (uintptr_t)p;

    if (!p)
        return NULL;
    for (b = 0; b < filc_nbuckets; b++) {
        for (o = buckets[b]; o; o = o->next) {
            uintptr_t lo;
            if (o->flags & FILC_FREE)
                continue;
            lo = (uintptr_t)o->payload;
            if (o->payload && a >= lo && a - lo < o->size)
                return o;
        }
    }
    return NULL;
}

/* Copy pointer capabilities for the aligned slots inside [d, d+n).
 * Snapshot first: an overlapping move can otherwise reuse a slot
 * after its source capability has already been replaced. */
void filc_xfer_caps(void *d, void *s, size_t n)
{
    filc_object *od, *os;
    uintptr_t ds, ss, a, end;
    size_t i, count;
    void **saved;

    if (!n || d == s)
        return;
    filc_lock();
    od = filc_object_at(d);
    os = filc_object_at(s);
    if (!od || !os) {
        filc_unlock();
        return;
    }
    ds = (uintptr_t)d;
    ss = (uintptr_t)s;
    end = ds + n;
    a = (ds + sizeof(void *) - 1) & ~(uintptr_t)(sizeof(void *) - 1);
    count = (a + sizeof(void *) <= end) ? (size_t)((end - a) / sizeof(void *)) : 0;
    saved = NULL;
    if (count) {
        saved = malloc(count * sizeof(void *));
        if (!saved) {
            filc_unlock();
            filc_panic("out of memory");
        }
        for (i = 0; i < count; i++) {
            uintptr_t src = ss + ((a + i * sizeof(void *)) - ds);
            saved[i] = NULL;
            if (os->aux && !(src & (sizeof(void *) - 1))
                && src >= (uintptr_t)os->payload) {
                size_t si = (size_t)((src - (uintptr_t)os->payload) / sizeof(void *));
                if (si < filc_naux(os))
                    saved[i] = (void *)os->aux[si];
            }
        }
        for (i = 0; i < count; i++) {
            uintptr_t dst = a + i * sizeof(void *);
            size_t di;
            if (dst < (uintptr_t)od->payload)
                continue;
            di = (size_t)((dst - (uintptr_t)od->payload) / sizeof(void *));
            if (di >= filc_naux(od))
                continue;
            if (saved[i] || od->aux) {
                filc_ensure_aux(od);
                od->aux[di] = (uintptr_t)saved[i];
            }
        }
    }
    filc_unlock();
    free(saved);
}

void *filc_memcpy(void *dl, void *d, void *sl, void *s, size_t n)
{
    filc_check(dl, d, n, 1);
    filc_check(sl, s, n, 0);
    if (n && d != s)
        memcpy(d, s, n);
    filc_lock();
    filc_copy_aux(dl, d, sl, s, n);
    filc_unlock();
    filc_ret_cap = dl;
    return d;
}

/* dest+n. The capability stays the destination. */
void *filc_mempcpy(void *dl, void *d, void *sl, void *s, size_t n)
{
    filc_memcpy(dl, d, sl, s, n);
    return (char *)d + n;
}

void *filc_memmove(void *dl, void *d, void *sl, void *s, size_t n)
{
    void *saved = NULL;
    size_t i, count = 0;
    uintptr_t ds, a = 0, end = 0;
    filc_check(dl, d, n, 1);
    filc_check(sl, s, n, 0);
    /* Snapshot source caps before the payload move. Same-object overlap
     * would otherwise observe already-moved aux entries. */
    filc_lock();
    if (n) {
        ds = (uintptr_t)d;
        end = ds + n;
        a = (ds + sizeof(void *) - 1) & ~(uintptr_t)(sizeof(void *) - 1);
        count = (a + sizeof(void *) <= end) ? (size_t)((end - a) / sizeof(void *)) : 0;
        if (count) {
            saved = malloc(count * sizeof(void *));
            if (!saved) {
                filc_unlock();
                filc_panic("out of memory");
            }
            for (i = 0; i < count; i++) {
                void *src = (char *)s + ((a + i * sizeof(void *)) - ds);
                filc_object *os = filc_lookup(sl);
                ((void **)saved)[i] = NULL;
                if (os && os->aux && !((uintptr_t)src & (sizeof(void *) - 1))) {
                    uintptr_t so = (uintptr_t)src;
                    uintptr_t lo = (uintptr_t)os->payload;
                    if (so >= lo) {
                        size_t si = (size_t)((so - lo) / sizeof(void *));
                        if (si < filc_naux(os))
                            ((void **)saved)[i] = (void *)os->aux[si];
                    }
                }
            }
        }
    }
    filc_unlock();
    if (n)
        memmove(d, s, n);
    filc_lock();
    if (count && saved) {
        filc_object *od = filc_lookup(dl);
        if (od) {
            for (i = 0; i < count; i++) {
                void *dst = (void *)(a + i * sizeof(void *));
                size_t di;
                uintptr_t lo = (uintptr_t)od->payload;
                if ((uintptr_t)dst < lo)
                    continue;
                di = (size_t)(((uintptr_t)dst - lo) / sizeof(void *));
                if (di >= filc_naux(od))
                    continue;
                if (((void **)saved)[i] || od->aux) {
                    filc_ensure_aux(od);
                    od->aux[di] = (uintptr_t)((void **)saved)[i];
                }
            }
        }
    }
    filc_unlock();
    free(saved);
    filc_ret_cap = dl;
    return d;
}

/* bcopy(src, dest, n). Source is the first pointer, unlike memcpy. */
void filc_bcopy(void *sl, void *s, void *dl, void *d, size_t n)
{
    filc_memmove(dl, d, sl, s, n);
}

void *filc_memset(void *dl, void *d, int c, size_t n)
{
    filc_check(dl, d, n, 1);
    if (n)
        memset(d, c, n);
    /* InvisiCaps: integer fill does not clear pointer capabilities. */
    filc_ret_cap = dl;
    return d;
}

size_t filc_strlen(void *lower, const char *s)
{
    size_t n = 0;
    for (;;) {
        filc_check(lower, (void *)(s + n), 1, 0);
        if (s[n] == 0)
            return n;
        n++;
    }
}

