/* filc_libdl.c - dynamic linker names for -filc -nostdlib.
 * Compiled with -filc, one object, so the names share the loader.
 * A program that defines one of them still gets this object if it
 * calls another. Calls go to filc_so_*, not back through the public
 * names: those are intercepted in this translation unit.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 */
extern void *filc_so_open(const char *file, int flags);
extern void *filc_so_sym(void *handle, const char *name);
extern int filc_so_close(void *handle);
extern char *filc_so_error(void);
extern void *filc_so_failmsg(const char *s);
extern int filc_so_query(const void *addr);
extern void *filc_so_q_base(void);
extern void *filc_so_q_name(void);
extern void *filc_so_q_sname(void);
extern void *filc_so_q_saddr(void);
extern void *filc_so_q_sym(void);
extern void *filc_so_q_link(void);
extern int filc_so_nmod(void);
extern unsigned long filc_so_mod_addr(int index);
extern void *filc_so_mod_name(int index);
extern void *filc_so_mod_phdr(int index);
extern unsigned filc_so_mod_phnum(int index);
extern int filc_so_live(void *handle);
extern void *filc_so_self(void *handle);
extern void filc_check_func(void *lower, void *ptr);
extern void filc_panic(const char *msg);

struct filc_dl_info {
    const char *fname;
    void *fbase;
    const char *sname;
    void *saddr;
};

struct filc_dl_pi {
    unsigned long addr;
    const char *name;
    const void *phdr;
    unsigned short phnum;
    unsigned short pad0;
    unsigned int pad1;
    unsigned long adds;
    unsigned long subs;
    unsigned long tls_modid;
    void *tls_data;
};

static void filc_dl_cstr(const char *s)
{
    while (*s)
        s++;
}

static void filc_dl_wbytes(void *p, unsigned n)
{
    unsigned char *b = p;
    unsigned i;
    for (i = 0; i < n; i++) {
        unsigned char t = b[i];
        b[i] = t;
    }
}

static void filc_dl_fill(struct filc_dl_info *d)
{
    d->fname = filc_so_q_name();
    d->fbase = filc_so_q_base();
    d->sname = filc_so_q_sname();
    d->saddr = filc_so_q_saddr();
}

void *dlopen(const char *file, int flags)
{
    if (file)
        filc_dl_cstr(file);
    return filc_so_open(file, flags);
}

void *dlsym(void *handle, const char *name)
{
    filc_dl_cstr(name);
    return filc_so_sym(handle, name);
}

int dlclose(void *handle)
{
    return filc_so_close(handle);
}

char *dlerror(void)
{
    return filc_so_error();
}

void *dlmopen(long lmid, const char *file, int flags)
{
    if (file)
        filc_dl_cstr(file);
    if (lmid != 0 && lmid != -1)
        return filc_so_failmsg("unsupported namespace");
    return filc_so_open(file, flags);
}

void *dlvsym(void *handle, const char *name, const char *version)
{
    /* No version table is recorded. An unversioned symbol is returned
     * for any version string that has a NUL. */
    filc_dl_cstr(name);
    filc_dl_cstr(version);
    return filc_so_sym(handle, name);
}

int dladdr(const void *addr, void *info)
{
    filc_dl_wbytes(info, 32);
    if (!filc_so_query(addr))
        return 0;
    filc_dl_fill(info);
    return 1;
}

int dladdr1(const void *addr, void *info, void **extra, int flags)
{
    filc_dl_wbytes(info, 32);
    if (flags == 1 || flags == 2)
        filc_dl_wbytes(extra, 8);
    if (!filc_so_query(addr))
        return 0;
    filc_dl_fill(info);
    if (flags == 1)
        *extra = filc_so_q_sym();
    else if (flags == 2)
        *extra = filc_so_q_link();
    return 1;
}

int dlinfo(void *handle, int request, void *info)
{
    if (request != 1 && request != 2) {
        filc_so_failmsg("unsupported dlinfo request");
        return -1;
    }
    if (!info)
        filc_panic("null capability");
    filc_dl_wbytes(info, 8);
    if (!filc_so_live(handle))
        filc_panic("bad capability");
    if (request == 1) {
        *(long *)info = 0;
        return 0;
    }
    *(void **)info = filc_so_self(handle);
    return 0;
}

int dl_iterate_phdr(int (*cb)(struct filc_dl_pi *, unsigned long, void *),
    void *data)
{
    int n, i;
    filc_check_func(cb, cb);
    n = filc_so_nmod();
    for (i = 0; i < n; i++) {
        struct filc_dl_pi info;
        unsigned char *z = (unsigned char *)&info;
        int k, rc;
        for (k = 0; k < (int)sizeof info; k++)
            z[k] = 0;
        info.addr = filc_so_mod_addr(i);
        info.name = filc_so_mod_name(i);
        info.phdr = filc_so_mod_phdr(i);
        info.phnum = (unsigned short)filc_so_mod_phnum(i);
        rc = cb(&info, sizeof info, data);
        if (rc)
            return rc;
    }
    return 0;
}
