/* filc_so.c - load one x86_64 ET_DYN for -filc -nostdlib.
 *
 * Compiled without -filc. The checked dlopen in filc_libdl.c calls
 * these. Build the object with tcc -filc -c, then tcc -shared
 * -nostdlib without -filc, so filc_* stay undefined and resolve to
 * this program's runtime. Host libc's libdl is not used.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 */
#include <stddef.h>
#include <stdint.h>
#include <elf.h>

extern long filc_syscall(long n, long a, long b, long c, long d, long e,
    long f);
extern void *filc_cover(void *payload, size_t size, unsigned flags);
extern void filc_set_ret(void *lower);
extern void filc_panic(const char *msg);
extern void *filc_track_mark(void);
extern void filc_label_clear(void);
extern void filc_untrack_to(void *mark);
extern void filc_track(void *lower);
extern void filc_check(void *lower, void *ptr, size_t size, int write);
extern void *filc_malloc(unsigned long n);
extern void filc_free(void *lower, void *ptr);

#define FILC_SO_RO   1
#define FILC_SO_FUNC 2
#define FILC_SO_DL   16
#define FILC_SO_MAX  (64u * 1024u * 1024u)

struct filc_so {
    struct filc_so *next;
    uintptr_t bias;
    uintptr_t map;
    size_t span;
    const Elf64_Sym *sym;
    const char *str;
    size_t strsz;
    uint32_t nsym;
    int alive;
    int main;
    uint32_t phnum;
    Elf64_Phdr *phdr;
    char *path;
};

static struct filc_so *filc_so_list;
static struct filc_so filc_so_main;
static int filc_so_main_ready;
static char filc_so_err[160];
static int filc_so_have_err;
static struct filc_so *filc_so_hit;
static const Elf64_Sym *filc_so_hit_sym;
static void *filc_so_hit_saddr;
static int filc_so_hit_kind;
static size_t filc_so_hit_sz;

static void filc_so_set(const char *s)
{
    unsigned i;
    filc_so_have_err = 1;
    for (i = 0; i + 1 < sizeof filc_so_err && s[i]; i++)
        filc_so_err[i] = s[i];
    filc_so_err[i] = 0;
}

static void filc_so_clear(void)
{
    filc_so_have_err = 0;
    filc_so_err[0] = 0;
}

static int filc_so_eq(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *a == *b;
}

static int filc_so_eq_n(const char *a, size_t na, const char *b)
{
    size_t i;
    for (i = 0; i < na; i++) {
        if (a[i] != b[i])
            return 0;
        if (a[i] == 0)
            return 1;
    }
    return 0;
}

static int filc_so_fit(uintptr_t base, size_t span, uintptr_t p, size_t n)
{
    if (p < base)
        return 0;
    if (p - base > span)
        return 0;
    if (n > span - (p - base))
        return 0;
    return 1;
}

static int filc_so_ptr(uintptr_t bias, uintptr_t map, size_t span,
    uintptr_t vaddr, size_t n, uintptr_t *out)
{
    if (vaddr > ~(uintptr_t)0 - bias)
        return 0;
    if (!filc_so_fit(map, span, bias + vaddr, n))
        return 0;
    *out = bias + vaddr;
    return 1;
}

static void *filc_so_exp(const char *name)
{
    static const struct {
        const char *name;
        void *fn;
    } tab[] = {
        { "filc_track_mark", (void *)filc_track_mark },
        { "filc_label_clear", (void *)filc_label_clear },
        { "filc_untrack_to", (void *)filc_untrack_to },
        { "filc_cover", (void *)filc_cover },
        { "filc_track", (void *)filc_track },
        { "filc_check", (void *)filc_check },
        { "filc_malloc", (void *)filc_malloc },
        { "filc_free", (void *)filc_free },
        { "filc_panic", (void *)filc_panic },
        { "filc_syscall", (void *)filc_syscall },
    };
    unsigned i;
    for (i = 0; i < sizeof tab / sizeof tab[0]; i++) {
        if (filc_so_eq(tab[i].name, name))
            return tab[i].fn;
    }
    return 0;
}

static void *filc_so_find(struct filc_so *so, const char *name, int *kind,
    size_t *sz)
{
    uint32_t i;
    *kind = 0;
    *sz = 0;
    if (!so->sym)
        return 0;
    for (i = 1; i < so->nsym; i++) {
        const Elf64_Sym *sy = &so->sym[i];
        unsigned type;
        if (!sy->st_name || sy->st_name >= so->strsz ||
            sy->st_shndx == SHN_UNDEF)
            continue;
        if (!filc_so_eq_n(so->str + sy->st_name, so->strsz - sy->st_name,
                name))
            continue;
        type = ELF64_ST_TYPE(sy->st_info);
        if (type == STT_FUNC) {
            uintptr_t p;
            if (!filc_so_ptr(so->bias, so->map, so->span, sy->st_value, 1, &p))
                continue;
            *kind = 1;
            return (void *)p;
        }
        if (type == STT_OBJECT) {
            uintptr_t p;
            size_t n = (size_t)sy->st_size;
            if (n > FILC_SO_MAX)
                continue;
            if (!filc_so_ptr(so->bias, so->map, so->span, sy->st_value,
                    n ? n : 1, &p))
                continue;
            *kind = 2;
            *sz = n;
            return (void *)p;
        }
    }
    return 0;
}

static void *filc_so_lookup(struct filc_so *only, const char *name, int *kind,
    size_t *sz)
{
    void *p;
    struct filc_so *so;
    p = filc_so_exp(name);
    if (p && !only) {
        *kind = 1;
        *sz = 0;
        return p;
    }
    if (only)
        return filc_so_find(only, name, kind, sz);
    for (so = filc_so_list; so; so = so->next) {
        if (!so->alive)
            continue;
        p = filc_so_find(so, name, kind, sz);
        if (p)
            return p;
    }
    return 0;
}

static int filc_so_reloc(struct filc_so *so, Elf64_Rela *r, size_t n,
    const Elf64_Sym *symtab, const char *str, uint32_t nsym)
{
    size_t i;
    for (i = 0; i < n; i++) {
        Elf64_Rela *e = &r[i];
        uint32_t type = ELF64_R_TYPE(e->r_info);
        uint32_t si = ELF64_R_SYM(e->r_info);
        uintptr_t locp;
        size_t locn;
        uintptr_t val = 0;
        if (type != R_X86_64_RELATIVE && type != R_X86_64_64 &&
            type != R_X86_64_GLOB_DAT && type != R_X86_64_JUMP_SLOT &&
            type != R_X86_64_PC32) {
            filc_so_set("unsupported relocation");
            return -1;
        }
        locn = (type == R_X86_64_PC32) ? 4 : 8;
        if (!filc_so_ptr(so->bias, so->map, so->span, e->r_offset, locn,
                &locp)) {
            filc_so_set("relocation is outside the object");
            return -1;
        }
        if (type == R_X86_64_RELATIVE) {
            if ((uintptr_t)e->r_addend > ~(uintptr_t)0 - so->bias) {
                filc_so_set("relocation is outside the object");
                return -1;
            }
            *(uintptr_t *)locp = so->bias + (uintptr_t)e->r_addend;
            continue;
        }
        if (si >= nsym) {
            filc_so_set("bad relocation symbol");
            return -1;
        }
        if (symtab[si].st_shndx == SHN_ABS) {
            val = symtab[si].st_value;
        } else if (symtab[si].st_shndx != SHN_UNDEF) {
            uintptr_t p;
            if (!filc_so_ptr(so->bias, so->map, so->span, symtab[si].st_value,
                    1, &p)) {
                filc_so_set("symbol is outside the object");
                return -1;
            }
            val = p;
        } else if (symtab[si].st_name) {
            int kind = 0;
            size_t sz = 0;
            size_t off = symtab[si].st_name;
            size_t k;
            void *p;
            if (off >= so->strsz) {
                filc_so_set("bad symbol name");
                return -1;
            }
            for (k = off; k < so->strsz && str[k]; k++)
                ;
            if (k == so->strsz) {
                filc_so_set("bad symbol name");
                return -1;
            }
            p = filc_so_lookup(0, str + off, &kind, &sz);
            if (!p) {
                if (ELF64_ST_BIND(symtab[si].st_info) == STB_WEAK) {
                    val = 0;
                } else {
                    filc_so_set("undefined symbol");
                    return -1;
                }
            } else {
                val = (uintptr_t)p;
            }
        }
        if ((uintptr_t)e->r_addend > ~(uintptr_t)0 - val) {
            filc_so_set("relocation is outside the object");
            return -1;
        }
        val += (uintptr_t)e->r_addend;
        if (type == R_X86_64_PC32) {
            int64_t diff = (int64_t)val - (int64_t)locp;
            if (diff != (int32_t)diff) {
                filc_so_set("relocation is out of range");
                return -1;
            }
            *(int32_t *)locp = (int32_t)diff;
        } else {
            *(uintptr_t *)locp = val;
        }
    }
    return 0;
}

static void filc_so_unmap(struct filc_so *so)
{
    if (so->map)
        filc_syscall(11, (long)so->map, (long)so->span, 0, 0, 0, 0);
    so->map = 0;
    so->alive = 0;
}

static void *filc_so_fail(unsigned char *img, long isz, uintptr_t map,
    size_t span, const char *msg)
{
    if (map && span)
        filc_syscall(11, (long)map, (long)span, 0, 0, 0, 0);
    if (img && isz > 0)
        filc_syscall(11, (long)img, isz, 0, 0, 0, 0);
    filc_so_set(msg);
    filc_set_ret(0);
    return 0;
}

static struct filc_so *filc_so_known(void *handle)
{
    struct filc_so *so;
    if (handle == &filc_so_main)
        return &filc_so_main;
    for (so = filc_so_list; so; so = so->next) {
        if (so == handle)
            return so;
    }
    return 0;
}

void *filc_so_open(const char *file, int flags)
{
    unsigned char *img;
    Elf64_Ehdr *eh;
    Elf64_Phdr *ph;
    Elf64_Dyn *dyn;
    long fd, sz, i;
    uintptr_t lo, hi, bias, raw, map;
    size_t span;
    size_t strsz;
    struct filc_so *so;
    const Elf64_Sym *symtab = 0;
    const char *str = 0;
    uint32_t *hash = 0;
    Elf64_Rela *rela = 0, *jmprel = 0;
    size_t relasz = 0, pltrelsz = 0;
    uint32_t nsym = 0;
    strsz = 0;
    map = 0;
    (void)flags;
    filc_so_clear();
    if (!file) {
        if (!filc_so_main_ready) {
            filc_so_main.alive = 1;
            filc_so_main.main = 1;
            filc_cover(&filc_so_main, 0, FILC_SO_DL);
            filc_so_main_ready = 1;
        }
        filc_set_ret(&filc_so_main);
        return &filc_so_main;
    }
    fd = filc_syscall(257, -100, (long)file, 0x80000, 0, 0, 0);
    if (fd < 0) {
        filc_so_set("cannot open file");
        filc_set_ret(0);
        return 0;
    }
    sz = filc_syscall(8, fd, 0, 2, 0, 0, 0);
    filc_syscall(8, fd, 0, 0, 0, 0, 0);
    if (sz < (long)sizeof(Elf64_Ehdr) || (unsigned long)sz > FILC_SO_MAX) {
        filc_syscall(3, fd, 0, 0, 0, 0, 0);
        filc_so_set("file is not a shared object");
        filc_set_ret(0);
        return 0;
    }
    img = (unsigned char *)filc_syscall(9, 0, sz, 1, 2, fd, 0);
    filc_syscall(3, fd, 0, 0, 0, 0, 0);
    if (img == (unsigned char *)-1) {
        filc_so_set("cannot map file");
        filc_set_ret(0);
        return 0;
    }
    eh = (Elf64_Ehdr *)img;
    if (eh->e_ident[0] != 0x7f || eh->e_ident[1] != 'E' ||
        eh->e_ident[2] != 'L' || eh->e_ident[3] != 'F' ||
        eh->e_ident[4] != ELFCLASS64 || eh->e_machine != EM_X86_64 ||
        eh->e_type != ET_DYN || eh->e_phentsize != sizeof(Elf64_Phdr) ||
        eh->e_phnum == 0 || eh->e_phnum > 64 ||
        eh->e_phoff > (Elf64_Off)sz ||
        eh->e_phoff + (Elf64_Off)eh->e_phnum * sizeof(Elf64_Phdr) >
        (Elf64_Off)sz) {
        filc_syscall(11, (long)img, sz, 0, 0, 0, 0);
        filc_so_set("file is not a shared object");
        filc_set_ret(0);
        return 0;
    }
    ph = (Elf64_Phdr *)(img + eh->e_phoff);
    lo = ~(uintptr_t)0;
    hi = 0;
    for (i = 0; i < eh->e_phnum; i++) {
        uintptr_t end;
        if (ph[i].p_type != PT_LOAD)
            continue;
        if (ph[i].p_vaddr > FILC_SO_MAX || ph[i].p_memsz > FILC_SO_MAX ||
            ph[i].p_filesz > ph[i].p_memsz ||
            ph[i].p_vaddr + ph[i].p_memsz < ph[i].p_vaddr)
            return filc_so_fail(img, sz, 0, 0, "shared object is truncated");
        if (ph[i].p_vaddr < lo)
            lo = ph[i].p_vaddr;
        end = ph[i].p_vaddr + ph[i].p_memsz;
        if (end > hi)
            hi = end;
        if (ph[i].p_filesz &&
            (ph[i].p_offset > (Elf64_Off)sz ||
             ph[i].p_filesz > (Elf64_Off)sz - ph[i].p_offset))
            return filc_so_fail(img, sz, 0, 0, "shared object is truncated");
    }
    if (lo == ~(uintptr_t)0 || hi <= lo || hi - lo > FILC_SO_MAX - 4095)
        return filc_so_fail(img, sz, 0, 0, "shared object has no load segment");
    lo &= ~(uintptr_t)4095;
    span = (hi - lo + 4095) & ~(size_t)4095;
    if (!span || span > FILC_SO_MAX)
        return filc_so_fail(img, sz, 0, 0, "shared object has no load segment");
    raw = (uintptr_t)filc_syscall(9, 0, (long)span, 3, 0x22, -1, 0);
    if (raw == (uintptr_t)-1 || lo > raw)
        return filc_so_fail(img, sz, raw == (uintptr_t)-1 ? 0 : raw,
            raw == (uintptr_t)-1 ? 0 : span, "cannot map object");
    bias = raw - lo;
    map = raw;
    for (i = 0; i < eh->e_phnum; i++) {
        unsigned char *d, *s;
        size_t n, z;
        uintptr_t dest;
        if (ph[i].p_type != PT_LOAD || !ph[i].p_memsz)
            continue;
        if (!filc_so_ptr(bias, map, span, ph[i].p_vaddr,
                (size_t)ph[i].p_memsz, &dest))
            return filc_so_fail(img, sz, map, span, "shared object is truncated");
        d = (unsigned char *)dest;
        s = img + ph[i].p_offset;
        for (n = 0; n < ph[i].p_filesz; n++)
            d[n] = s[n];
        for (z = ph[i].p_filesz; z < ph[i].p_memsz; z++)
            d[z] = 0;
    }
    {
        uintptr_t dyn_addr = 0;
        size_t dyn_bytes = 0;
        Elf64_Dyn *dyn_end;
        int saw_null = 0;
        dyn = 0;
        for (i = 0; i < eh->e_phnum; i++) {
            if (ph[i].p_type == PT_DYNAMIC) {
                dyn_bytes = (size_t)ph[i].p_filesz;
                if (dyn_bytes < sizeof(Elf64_Dyn) ||
                    !filc_so_ptr(bias, map, span, ph[i].p_vaddr, dyn_bytes,
                        &dyn_addr))
                    return filc_so_fail(img, sz, map, span,
                        "shared object has no dynamic section");
                break;
            }
        }
        if (!dyn_addr)
            return filc_so_fail(img, sz, map, span,
                "shared object has no dynamic section");
        dyn = (Elf64_Dyn *)dyn_addr;
        dyn_end = (Elf64_Dyn *)(dyn_addr +
            (dyn_bytes / sizeof(Elf64_Dyn)) * sizeof(Elf64_Dyn));
        for (; dyn < dyn_end; dyn++) {
            uintptr_t p;
            if (dyn->d_tag == DT_NULL) {
                saw_null = 1;
                break;
            }
            if (dyn->d_tag == DT_NEEDED)
                return filc_so_fail(img, sz, map, span,
                    "shared object needs another library");
            if (dyn->d_tag == DT_SYMTAB) {
                if (!filc_so_ptr(bias, map, span, dyn->d_un.d_ptr,
                        sizeof(Elf64_Sym), &p))
                    return filc_so_fail(img, sz, map, span, "bad dynamic pointer");
                symtab = (Elf64_Sym *)p;
            } else if (dyn->d_tag == DT_STRTAB) {
                if (!filc_so_ptr(bias, map, span, dyn->d_un.d_ptr, 1, &p))
                    return filc_so_fail(img, sz, map, span, "bad dynamic pointer");
                str = (char *)p;
            } else if (dyn->d_tag == DT_STRSZ) {
                strsz = (size_t)dyn->d_un.d_val;
            } else if (dyn->d_tag == DT_HASH) {
                if (!filc_so_ptr(bias, map, span, dyn->d_un.d_ptr, 8, &p))
                    return filc_so_fail(img, sz, map, span, "bad dynamic pointer");
                hash = (uint32_t *)p;
            } else if (dyn->d_tag == DT_RELA) {
                if (!filc_so_ptr(bias, map, span, dyn->d_un.d_ptr,
                        sizeof(Elf64_Rela), &p))
                    return filc_so_fail(img, sz, map, span, "bad dynamic pointer");
                rela = (Elf64_Rela *)p;
            } else if (dyn->d_tag == DT_RELASZ) {
                relasz = (size_t)dyn->d_un.d_val;
            } else if (dyn->d_tag == DT_JMPREL) {
                if (!filc_so_ptr(bias, map, span, dyn->d_un.d_ptr,
                        sizeof(Elf64_Rela), &p))
                    return filc_so_fail(img, sz, map, span, "bad dynamic pointer");
                jmprel = (Elf64_Rela *)p;
            } else if (dyn->d_tag == DT_PLTRELSZ) {
                pltrelsz = (size_t)dyn->d_un.d_val;
            }
        }
        if (!saw_null)
            return filc_so_fail(img, sz, map, span,
                "shared object has no dynamic section");
    }
    if (hash)
        nsym = hash[1];
    if (nsym > FILC_SO_MAX / sizeof(Elf64_Sym) || strsz > FILC_SO_MAX)
        return filc_so_fail(img, sz, map, span, "shared object has no symbol table");
    if (!symtab || !str || !strsz || !nsym ||
        !filc_so_fit(map, span, (uintptr_t)symtab,
            (size_t)nsym * sizeof(Elf64_Sym)) ||
        !filc_so_fit(map, span, (uintptr_t)str, strsz))
        return filc_so_fail(img, sz, map, span, "shared object has no symbol table");
    if (relasz && (!rela || relasz > FILC_SO_MAX ||
            relasz % sizeof(Elf64_Rela) ||
            !filc_so_fit(map, span, (uintptr_t)rela, relasz)))
        return filc_so_fail(img, sz, map, span, "relocation is outside the object");
    if (pltrelsz && (!jmprel || pltrelsz > FILC_SO_MAX ||
            pltrelsz % sizeof(Elf64_Rela) ||
            !filc_so_fit(map, span, (uintptr_t)jmprel, pltrelsz)))
        return filc_so_fail(img, sz, map, span, "relocation is outside the object");
    {
        size_t plen = 0;
        size_t phbytes, bytes, mapn, base;
        char *pathmem;
        Elf64_Phdr *phcopy;
        while (file[plen])
            plen++;
        phbytes = (size_t)eh->e_phnum * sizeof(Elf64_Phdr);
        base = (sizeof(struct filc_so) + 7u) & ~(size_t)7;
        if (plen > FILC_SO_MAX || phbytes > FILC_SO_MAX ||
            base > FILC_SO_MAX - phbytes ||
            base + phbytes > FILC_SO_MAX - plen - 1)
            return filc_so_fail(img, sz, map, span, "out of memory");
        bytes = base + phbytes + plen + 1;
        mapn = (bytes + 4095u) & ~(size_t)4095;
        so = (struct filc_so *)filc_syscall(9, 0, (long)mapn, 3, 0x22, -1, 0);
        if (so == (struct filc_so *)-1)
            return filc_so_fail(img, sz, map, span, "out of memory");
        /* Keep a copy. The file image is unmapped, and a later mprotect
         * can make the load segment read-only. */
        phcopy = (Elf64_Phdr *)((unsigned char *)so + base);
        pathmem = (char *)phcopy + phbytes;
        for (i = 0; i < eh->e_phnum; i++)
            phcopy[i] = ph[i];
        for (i = 0; i < (long)plen; i++)
            pathmem[i] = file[i];
        pathmem[plen] = 0;
        so->next = filc_so_list;
        so->bias = bias;
        so->map = map;
        so->span = span;
        so->sym = symtab;
        so->str = str;
        so->strsz = strsz;
        so->nsym = nsym;
        so->alive = 1;
        so->main = 0;
        so->phnum = eh->e_phnum;
        so->phdr = phcopy;
        so->path = pathmem;
        filc_so_list = so;
    }
    if ((rela && relasz &&
            filc_so_reloc(so, rela, relasz / sizeof(Elf64_Rela),
                symtab, str, nsym)) ||
        (jmprel && pltrelsz &&
            filc_so_reloc(so, jmprel, pltrelsz / sizeof(Elf64_Rela),
                symtab, str, nsym))) {
        filc_so_unmap(so);
        filc_syscall(11, (long)img, sz, 0, 0, 0, 0);
        filc_set_ret(0);
        return 0;
    }
    for (i = 0; i < eh->e_phnum; i++) {
        uintptr_t va, dest;
        size_t len, off, msz;
        int prot = 0;
        long rc;
        if (ph[i].p_type != PT_LOAD)
            continue;
        if (ph[i].p_flags & PF_R)
            prot |= 1;
        if (ph[i].p_flags & PF_W)
            prot |= 2;
        if (ph[i].p_flags & PF_X)
            prot |= 4;
        msz = (size_t)ph[i].p_memsz;
        if (!msz)
            continue;
        off = (size_t)(ph[i].p_vaddr & 4095);
        va = ph[i].p_vaddr & ~(uintptr_t)4095;
        len = (off + msz + 4095) & ~(size_t)4095;
        if (!len || !filc_so_ptr(bias, map, span, va, len, &dest)) {
            filc_so_unmap(so);
            return filc_so_fail(img, sz, 0, 0, "cannot protect object");
        }
        rc = filc_syscall(10, (long)dest, (long)len, prot, 0, 0, 0);
        if (rc < 0) {
            filc_so_unmap(so);
            return filc_so_fail(img, sz, 0, 0, "cannot protect object");
        }
    }
    filc_syscall(11, (long)img, sz, 0, 0, 0, 0);
    filc_cover(so, 0, FILC_SO_DL);
    filc_set_ret(so);
    return so;
}

void *filc_so_sym(void *handle, const char *name)
{
    struct filc_so *so = 0;
    void *p;
    int kind = 0;
    size_t sz = 0;
    filc_so_clear();
    if (handle == (void *)-1) {
        filc_so_set("RTLD_NEXT is not available");
        filc_set_ret(0);
        return 0;
    }
    if (handle) {
        so = filc_so_known(handle);
        if (!so || !so->alive)
            filc_panic("bad capability");
        if (so->main)
            so = 0;
    }
    p = filc_so_lookup(so, name, &kind, &sz);
    if (!p) {
        filc_so_set("symbol not found");
        filc_set_ret(0);
        return 0;
    }
    if (kind == 1)
        filc_cover(p, 0, FILC_SO_FUNC);
    else
        filc_cover(p, sz, 0);
    filc_set_ret(p);
    return p;
}

int filc_so_close(void *handle)
{
    struct filc_so *so;
    filc_so_clear();
    if (handle == &filc_so_main)
        return 0;
    so = filc_so_known(handle);
    if (!so || !so->alive)
        filc_panic("bad capability");
    filc_so_unmap(so);
    return 0;
}

char *filc_so_error(void)
{
    if (!filc_so_have_err) {
        filc_set_ret(0);
        return 0;
    }
    filc_so_have_err = 0;
    filc_cover(filc_so_err, sizeof filc_so_err, 1);
    filc_set_ret(filc_so_err);
    return filc_so_err;
}

void *filc_so_failmsg(const char *s)
{
    filc_so_set(s);
    filc_set_ret(0);
    return 0;
}

static void *filc_so_ret(void *p, size_t n, unsigned flags)
{
    if (!p) {
        filc_set_ret(0);
        return 0;
    }
    filc_cover(p, n, flags);
    filc_set_ret(p);
    return p;
}

int filc_so_query(const void *addr)
{
    uintptr_t a = (uintptr_t)addr;
    struct filc_so *so;

    filc_so_hit = 0;
    filc_so_hit_sym = 0;
    filc_so_hit_saddr = 0;
    filc_so_hit_kind = 0;
    filc_so_hit_sz = 0;
    for (so = filc_so_list; so; so = so->next) {
        uintptr_t off;
        uint32_t i;
        const Elf64_Sym *best = 0;
        uintptr_t best_val = 0;
        if (!so->alive || !so->map || a < so->map || a >= so->map + so->span)
            continue;
        off = a - so->bias;
        if (so->sym) {
            for (i = 1; i < so->nsym; i++) {
                const Elf64_Sym *sy = &so->sym[i];
                unsigned type;
                uintptr_t val;
                if (!sy->st_name || sy->st_name >= so->strsz)
                    continue;
                if (sy->st_shndx == SHN_UNDEF || sy->st_shndx == SHN_ABS)
                    continue;
                type = ELF64_ST_TYPE(sy->st_info);
                if (type != STT_FUNC && type != STT_OBJECT)
                    continue;
                val = (uintptr_t)sy->st_value;
                if (val > off)
                    continue;
                if (!best || val >= best_val) {
                    best = sy;
                    best_val = val;
                }
            }
        }
        filc_so_hit = so;
        filc_so_hit_sym = best;
        if (best) {
            uintptr_t p;
            size_t n = 1;
            if (ELF64_ST_TYPE(best->st_info) == STT_OBJECT && best->st_size)
                n = (size_t)best->st_size;
            if (n > FILC_SO_MAX)
                n = 1;
            if (filc_so_ptr(so->bias, so->map, so->span, best->st_value, n, &p)) {
                filc_so_hit_saddr = (void *)p;
                if (ELF64_ST_TYPE(best->st_info) == STT_FUNC) {
                    filc_so_hit_kind = 1;
                    filc_so_hit_sz = 0;
                } else {
                    filc_so_hit_kind = 2;
                    filc_so_hit_sz = (size_t)best->st_size;
                }
            }
        }
        return 1;
    }
    return 0;
}

void *filc_so_q_base(void)
{
    size_t n;
    if (!filc_so_hit || !filc_so_hit->map)
        return filc_so_ret(0, 0, 0);
    n = filc_so_hit->span >= 4096 ? 4096 : filc_so_hit->span;
    return filc_so_ret((void *)filc_so_hit->map, n, FILC_SO_RO);
}

void *filc_so_q_name(void)
{
    char *s;
    size_t n = 0;
    if (!filc_so_hit || !filc_so_hit->path)
        return filc_so_ret(0, 0, 0);
    s = filc_so_hit->path;
    while (s[n])
        n++;
    return filc_so_ret(s, n + 1, FILC_SO_RO);
}

void *filc_so_q_sname(void)
{
    const char *s;
    size_t n = 0;
    size_t off, avail;
    if (!filc_so_hit || !filc_so_hit_sym || !filc_so_hit->str)
        return filc_so_ret(0, 0, 0);
    off = filc_so_hit_sym->st_name;
    if (off >= filc_so_hit->strsz)
        return filc_so_ret(0, 0, 0);
    s = filc_so_hit->str + off;
    avail = filc_so_hit->strsz - off;
    while (n < avail && s[n])
        n++;
    if (n < avail)
        n++;
    if (!n)
        n = 1;
    return filc_so_ret((void *)s, n, FILC_SO_RO);
}

void *filc_so_q_saddr(void)
{
    if (!filc_so_hit_saddr)
        return filc_so_ret(0, 0, 0);
    if (filc_so_hit_kind == 1)
        return filc_so_ret(filc_so_hit_saddr, 0, FILC_SO_FUNC);
    return filc_so_ret(filc_so_hit_saddr, filc_so_hit_sz, 0);
}

void *filc_so_q_sym(void)
{
    if (!filc_so_hit_sym)
        return filc_so_ret(0, 0, 0);
    return filc_so_ret((void *)filc_so_hit_sym, sizeof(Elf64_Sym), FILC_SO_RO);
}

void *filc_so_q_link(void)
{
    if (!filc_so_hit)
        return filc_so_ret(0, 0, 0);
    return filc_so_ret(filc_so_hit, 0, FILC_SO_DL);
}

static struct filc_so *filc_so_mod(int index)
{
    struct filc_so *so;
    int i = 0;
    for (so = filc_so_list; so; so = so->next) {
        if (!so->alive || !so->phdr || !so->phnum)
            continue;
        if (i == index)
            return so;
        i++;
    }
    return 0;
}

int filc_so_nmod(void)
{
    struct filc_so *so;
    int n = 0;
    for (so = filc_so_list; so; so = so->next) {
        if (so->alive && so->phdr && so->phnum)
            n++;
    }
    return n;
}

unsigned long filc_so_mod_addr(int index)
{
    struct filc_so *so = filc_so_mod(index);
    if (!so)
        return 0;
    return (unsigned long)so->bias;
}

void *filc_so_mod_name(int index)
{
    struct filc_so *so = filc_so_mod(index);
    char *s;
    size_t n = 0;
    if (!so || !so->path)
        return filc_so_ret(0, 0, 0);
    s = so->path;
    while (s[n])
        n++;
    return filc_so_ret(s, n + 1, FILC_SO_RO);
}

void *filc_so_mod_phdr(int index)
{
    struct filc_so *so = filc_so_mod(index);
    if (!so || !so->phdr || !so->phnum)
        return filc_so_ret(0, 0, 0);
    return filc_so_ret(so->phdr, (size_t)so->phnum * sizeof(Elf64_Phdr),
        FILC_SO_RO);
}

unsigned filc_so_mod_phnum(int index)
{
    struct filc_so *so = filc_so_mod(index);
    if (!so)
        return 0;
    return so->phnum;
}

int filc_so_live(void *handle)
{
    struct filc_so *so = filc_so_known(handle);
    return so && so->alive;
}

void *filc_so_self(void *handle)
{
    struct filc_so *so = filc_so_known(handle);
    if (!so || !so->alive)
        filc_panic("bad capability");
    return filc_so_ret(so, 0, FILC_SO_DL);
}
