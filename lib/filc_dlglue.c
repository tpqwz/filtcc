/* filc_dlglue.c - hosted -filc calls glibc libdl through these.
 * -filc -nostdlib links filc_host.c instead, which returns 0.
 * The nostdlib dlopen is a different symbol, in filc_libdl.c.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <link.h>

void *filc_host_dlopen(const char *file, int flags)
{
    return dlopen(file, flags);
}

void *filc_host_dlsym(void *handle, const char *name)
{
    return dlsym(handle, name);
}

int filc_host_dlclose(void *handle)
{
    return dlclose(handle);
}

char *filc_host_dlerror(void)
{
    return dlerror();
}

void *filc_host_dlmopen(Lmid_t lmid, const char *file, int flags)
{
    return dlmopen(lmid, file, flags);
}

void *filc_host_dlvsym(void *handle, const char *name, const char *version)
{
    return dlvsym(handle, name, version);
}

int filc_host_dladdr(const void *addr, Dl_info *info)
{
    return dladdr(addr, info);
}

int filc_host_dladdr1(const void *addr, Dl_info *info, void **extra, int flags)
{
    return dladdr1(addr, info, extra, flags);
}

int filc_host_dlinfo(void *handle, int request, void *info)
{
    return dlinfo(handle, request, info);
}

int filc_host_dl_iterate_phdr(
    int (*cb)(struct dl_phdr_info *, size_t, void *), void *data)
{
    return dl_iterate_phdr(cb, data);
}
