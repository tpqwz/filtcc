/* Included by filc_rt.c. Checked dlopen, dlsym, and the dladdr
 * family. */

/* Weak stand-ins. filc_dlglue.o (hosted) and filc_host.o (nostdlib)
 * define the strong versions. These bodies do not call glibc: a weak
 * reloc is kept even when a strong definition wins. */
__attribute__((weak))
void *filc_host_dlopen(const char *file, int flags)
{
    (void)file;
    (void)flags;
    return 0;
}

__attribute__((weak))
void *filc_host_dlsym(void *handle, const char *name)
{
    (void)handle;
    (void)name;
    return 0;
}

__attribute__((weak))
int filc_host_dlclose(void *handle)
{
    (void)handle;
    return 0;
}

__attribute__((weak))
char *filc_host_dlerror(void)
{
    return 0;
}

__attribute__((weak))
void *filc_host_dlmopen(Lmid_t lmid, const char *file, int flags)
{
    (void)lmid;
    (void)file;
    (void)flags;
    return 0;
}

__attribute__((weak))
void *filc_host_dlvsym(void *handle, const char *name, const char *version)
{
    (void)handle;
    (void)name;
    (void)version;
    return 0;
}

__attribute__((weak))
int filc_host_dladdr(const void *addr, Dl_info *info)
{
    (void)addr;
    (void)info;
    return 0;
}

__attribute__((weak))
int filc_host_dladdr1(const void *addr, Dl_info *info, void **extra, int flags)
{
    (void)addr;
    (void)info;
    (void)extra;
    (void)flags;
    return 0;
}

__attribute__((weak))
int filc_host_dlinfo(void *handle, int request, void *info)
{
    (void)handle;
    (void)request;
    (void)info;
    return 0;
}

__attribute__((weak))
int filc_host_dl_iterate_phdr(
    int (*cb)(struct dl_phdr_info *, size_t, void *), void *data)
{
    (void)cb;
    (void)data;
    return 0;
}

#define dlopen filc_host_dlopen
#define dlsym filc_host_dlsym
#define dlclose filc_host_dlclose
#define dlerror filc_host_dlerror
#define dlmopen filc_host_dlmopen
#define dlvsym filc_host_dlvsym
#define dladdr filc_host_dladdr
#define dladdr1 filc_host_dladdr1
#define dlinfo filc_host_dlinfo
#define dl_iterate_phdr filc_host_dl_iterate_phdr

/* A dlopen handle is not a byte object and not a heap object. free()
 * must not release linker memory, and the collector does not sweep it.
 * The flag is set here because filc_cover does not add flags to an
 * object it already knows. */
struct filc_seg {
    uintptr_t addr;
    uintptr_t hi;
    int found;
    int writable;
    int exec;
};

static int filc_seg_cb(struct dl_phdr_info *info, size_t sz, void *data)
{
    struct filc_seg *s = data;
    int i;
    (void)sz;
    for (i = 0; i < (int)info->dlpi_phnum; i++) {
        const ElfW(Phdr) *ph = &info->dlpi_phdr[i];
        uintptr_t lo, hi;
        if (ph->p_type != PT_LOAD)
            continue;
        lo = (uintptr_t)info->dlpi_addr + (uintptr_t)ph->p_vaddr;
        hi = lo + (uintptr_t)ph->p_memsz;
        if (s->addr >= lo && s->addr < hi) {
            s->found = 1;
            s->writable = (ph->p_flags & PF_W) != 0;
            s->exec = (ph->p_flags & PF_X) != 0;
            s->hi = hi;
            return 1;
        }
    }
    return 0;
}

struct filc_base {
    uintptr_t base;
    int found;
};

static int filc_base_cb(struct dl_phdr_info *info, size_t sz, void *data)
{
    struct filc_base *b = data;
    (void)sz;
    if ((uintptr_t)info->dlpi_addr == b->base) {
        b->found = 1;
        return 1;
    }
    return 0;
}

static int filc_mapping_present(uintptr_t base)
{
    struct filc_base b;
    b.base = base;
    b.found = 0;
    dl_iterate_phdr(filc_base_cb, &b);
    return b.found;
}

static void filc_dl_handle(void *lower, void *ptr)
{
    filc_object *o;
    if (!ptr || lower != ptr)
        filc_panic("bad capability");
    filc_lock();
    o = filc_lookup(ptr);
    filc_unlock();
    if (!o || o->payload != ptr || (o->flags & FILC_FREE) ||
        !(o->flags & FILC_DL))
        filc_panic("bad capability");
}

static void filc_publish_func(void *p)
{
    filc_object *o;
    filc_lock();
    o = filc_lookup(p);
    filc_unlock();
    if (o && (o->flags & FILC_FREE)) {
        filc_ret_cap = NULL;
        return;
    }
    if (!o)
        filc_cover(p, 0, FILC_FUNC);
    filc_ret_cap = p;
}

/* base is the symbol address. An existing object is left alone so a
 * -filc global is not grown. A new object is the symbol size, clamped
 * to the load segment that contains base. */
static void filc_publish_data(void *base, size_t sz, unsigned flags)
{
    filc_object *o;
    filc_lock();
    o = filc_lookup(base);
    filc_unlock();
    if (o && (o->flags & FILC_FREE)) {
        filc_ret_cap = NULL;
        return;
    }
    if (!o)
        filc_cover(base, sz, flags);
    filc_ret_cap = base;
}

/* Classify the address dlsym returned. Do not substitute an ent_*
 * wrapper: the caller may store the bits as an integer relocation. */
static void filc_publish_sym(void *p)
{
    Dl_info info;
    const ElfW(Sym) *sym = NULL;
    struct filc_seg seg;
    unsigned type;
    void *base;
    size_t sz;
    unsigned flags;

    if (!p) {
        filc_ret_cap = NULL;
        return;
    }
    memset(&info, 0, sizeof info);
    if (dladdr1(p, &info, (void **)&sym, RTLD_DL_SYMENT) && sym) {
        type = ELF64_ST_TYPE(sym->st_info);
        if (type == STT_FUNC || type == STT_GNU_IFUNC) {
            filc_publish_func(p);
            return;
        }
        if (type == STT_OBJECT && sym->st_size > 0) {
            base = info.dli_saddr ? info.dli_saddr : p;
            sz = (size_t)sym->st_size;
            memset(&seg, 0, sizeof seg);
            seg.addr = (uintptr_t)base;
            dl_iterate_phdr(filc_seg_cb, &seg);
            if (!seg.found || (uintptr_t)base >= seg.hi)
                sz = 0;
            else if (sz > seg.hi - (uintptr_t)base)
                sz = (size_t)(seg.hi - (uintptr_t)base);
            flags = (sz && seg.found && !seg.writable) ? FILC_READONLY : 0;
            filc_publish_data(base, sz, flags);
            return;
        }
        /* TLS, a zero-size object, or any other named type. Do not
         * turn it into code just because the bytes are executable. */
        base = info.dli_saddr ? info.dli_saddr : p;
        filc_publish_data(base, 0, 0);
        return;
    }
    /* Resolved IFUNC often has no symbol at the implementation.
     * Executable, non-writable bytes are still code. Anything else
     * (TLS, unknown data) is fail-closed: size 0, not callable. */
    memset(&seg, 0, sizeof seg);
    seg.addr = (uintptr_t)p;
    dl_iterate_phdr(filc_seg_cb, &seg);
    if (seg.found && seg.exec && !seg.writable)
        filc_publish_func(p);
    else
        filc_publish_data(p, 0, 0);
}

static void *filc_dl_opened(void *h)
{
    filc_object *o;
    if (!h) {
        filc_ret_cap = NULL;
        return NULL;
    }
    filc_cover(h, 0, FILC_DL);
    filc_lock();
    o = filc_lookup(h);
    if (o && o->size == 0 && !(o->flags & (FILC_FREE | FILC_HEAP | FILC_FUNC)))
        o->flags |= FILC_DL;
    if (!o || !(o->flags & FILC_DL)) {
        filc_unlock();
        filc_panic("bad capability");
    }
    filc_unlock();
    filc_ret_cap = h;
    return h;
}

void *filc_dlopen(void *lower, const char *file, int flags)
{
    if (file)
        filc_strlen(lower, file);
    return filc_dl_opened(dlopen(file, flags));
}

void *filc_dlmopen(Lmid_t lmid, void *lower, const char *file, int flags)
{
    if (file)
        filc_strlen(lower, file);
    return filc_dl_opened(dlmopen(lmid, file, flags));
}

static int filc_dl_same(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

/* A signal installer found by name bypasses the link-time wrappers, so
 * mask signals in the lock from here on. */
static void filc_dl_note_installer(const char *name)
{
    static const char *const names[] = {
        "signal", "ssignal", "bsd_signal", "sysv_signal", "__sysv_signal",
        "sigset", "sigaction", "__sigaction", "sigvec"
    };
    unsigned i;
    for (i = 0; i < sizeof names / sizeof names[0]; i++) {
        if (filc_dl_same(name, names[i])) {
            filc_enable_mask();
            return;
        }
    }
}

void *filc_dlsym(void *hl, void *handle, void *nl, const char *name)
{
    void *p;
    if (handle != RTLD_DEFAULT && handle != RTLD_NEXT)
        filc_dl_handle(hl, handle);
    filc_strlen(nl, name);
    filc_dl_note_installer(name);
    p = dlsym(handle, name);
    filc_publish_sym(p);
    return p;
}

void *filc_dlvsym(void *hl, void *handle, void *nl, const char *name,
    void *vl, const char *version)
{
    void *p;
    if (handle != RTLD_DEFAULT && handle != RTLD_NEXT)
        filc_dl_handle(hl, handle);
    filc_strlen(nl, name);
    filc_strlen(vl, version);
    filc_dl_note_installer(name);
    p = dlvsym(handle, name, version);
    filc_publish_sym(p);
    return p;
}

/* Linker strings are not always inside a PT_LOAD. Cover the terminator
 * and leave the bytes read-only. An existing object is not resized. */
static void filc_publish_ro_str(const char *s)
{
    size_t n;
    if (!s) {
        filc_ret_cap = NULL;
        return;
    }
    n = strlen(s);
    if (n == (size_t)-1)
        filc_panic("out of bounds");
    filc_publish_data((void *)s, n + 1, FILC_READONLY);
}

/* The load base is the start of one segment, not a whole DSO. A base
 * another namespace hides from dl_iterate_phdr stays size 0. */
static void filc_publish_map_base(void *base)
{
    struct filc_seg seg;
    size_t sz;
    unsigned flags;
    if (!base) {
        filc_ret_cap = NULL;
        return;
    }
    memset(&seg, 0, sizeof seg);
    seg.addr = (uintptr_t)base;
    dl_iterate_phdr(filc_seg_cb, &seg);
    if (!seg.found || (uintptr_t)base >= seg.hi) {
        filc_publish_data(base, 0, 0);
        return;
    }
    sz = (size_t)(seg.hi - (uintptr_t)base);
    flags = seg.writable ? 0 : FILC_READONLY;
    filc_publish_data(base, sz, flags);
}

static void filc_store_dlinfo(void *il, Dl_info *dst, const Dl_info *src)
{
    void *cap;
    filc_publish_ro_str(src->dli_fname);
    cap = filc_ret_cap;
    filc_store_ptr(il, &dst->dli_fname, cap, (uintptr_t)src->dli_fname);
    filc_publish_map_base(src->dli_fbase);
    cap = filc_ret_cap;
    filc_store_ptr(il, &dst->dli_fbase, cap, (uintptr_t)src->dli_fbase);
    filc_publish_ro_str(src->dli_sname);
    cap = filc_ret_cap;
    filc_store_ptr(il, &dst->dli_sname, cap, (uintptr_t)src->dli_sname);
    filc_publish_sym(src->dli_saddr);
    cap = filc_ret_cap;
    filc_store_ptr(il, &dst->dli_saddr, cap, (uintptr_t)src->dli_saddr);
    filc_ret_cap = NULL;
}

static void filc_publish_extra(void *extra, int flags)
{
    struct filc_seg seg;
    size_t sz;
    unsigned fl;
    if (!extra) {
        filc_ret_cap = NULL;
        return;
    }
    if (flags == RTLD_DL_LINKMAP) {
        filc_publish_data(extra, 0, 0);
        return;
    }
    if (flags != RTLD_DL_SYMENT) {
        filc_publish_data(extra, 0, 0);
        return;
    }
    memset(&seg, 0, sizeof seg);
    seg.addr = (uintptr_t)extra;
    dl_iterate_phdr(filc_seg_cb, &seg);
    sz = sizeof(ElfW(Sym));
    if (!seg.found || (uintptr_t)extra >= seg.hi)
        sz = 0;
    else if (sz > seg.hi - (uintptr_t)extra)
        sz = (size_t)(seg.hi - (uintptr_t)extra);
    fl = (sz && seg.found && !seg.writable) ? FILC_READONLY : 0;
    filc_publish_data(extra, sz, fl);
}

int filc_dladdr(const void *addr, void *il, Dl_info *info)
{
    Dl_info tmp;
    int r;
    filc_check(il, info, sizeof *info, 1);
    memset(&tmp, 0, sizeof tmp);
    r = dladdr(addr, &tmp);
    if (!r) {
        filc_ret_cap = NULL;
        return 0;
    }
    filc_store_dlinfo(il, info, &tmp);
    return r;
}

int filc_dladdr1(const void *addr, void *il, Dl_info *info,
    void *el, void **extra, int flags)
{
    Dl_info tmp;
    void *ex;
    void *cap;
    int r;
    filc_check(il, info, sizeof *info, 1);
    filc_check(el, extra, sizeof *extra, 1);
    memset(&tmp, 0, sizeof tmp);
    ex = NULL;
    r = dladdr1(addr, &tmp, &ex, flags);
    if (!r) {
        filc_ret_cap = NULL;
        return 0;
    }
    filc_store_dlinfo(il, info, &tmp);
    filc_publish_extra(ex, flags);
    cap = filc_ret_cap;
    filc_store_ptr(el, extra, cap, (uintptr_t)ex);
    filc_ret_cap = NULL;
    return r;
}

int filc_dlclose(void *lower, void *handle)
{
    struct link_map *map = NULL;
    uintptr_t base = 0;
    int have_base = 0;
    int r;
    filc_dl_handle(lower, handle);
    if (dlinfo(handle, RTLD_DI_LINKMAP, &map) == 0 && map) {
        base = (uintptr_t)map->l_addr;
        have_base = 1;
    }
    r = dlclose(handle);
    if (r != 0 || !have_base)
        return r;
    if (!filc_mapping_present(base))
        filc_uncover(handle);
    return r;
}

char *filc_dlerror(void)
{
    char *s;
    size_t n;
    s = dlerror();
    if (!s) {
        filc_ret_cap = NULL;
        return NULL;
    }
    n = strlen(s);
    if (n == (size_t)-1)
        filc_panic("out of bounds");
    filc_cover(s, n + 1, FILC_READONLY);
    filc_ret_cap = s;
    return s;
}

