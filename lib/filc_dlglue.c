/* filc_dlglue.c - hosted -filc calls glibc libdl through these.
 * -filc -nostdlib links filc_host.c instead, which returns 0.
 * The nostdlib dlopen is a different symbol, in filc_libdl.c.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 */
#define _GNU_SOURCE
#include <dlfcn.h>
#include <errno.h>
#include <link.h>
#include <signal.h>

extern void filc_note_signal(int sig, void *handler);

/* tccelf.c sends a program's references to these signal installers
 * here, so the runtime learns of a handler before it is installed. */
typedef void (*filc_sighandler)(int);
typedef filc_sighandler (*filc_signal_fn)(int, filc_sighandler);
typedef int (*filc_sigact_fn)(int, const struct sigaction *,
    struct sigaction *);

#define FILC_SIGNAL_WRAP(wrap, name) \
filc_sighandler wrap(int sig, filc_sighandler handler) \
{ \
    static filc_signal_fn real; \
    filc_signal_fn fn = real; \
    if (!fn) { \
        fn = (filc_signal_fn)dlsym(RTLD_DEFAULT, name); \
        if (!fn) { \
            errno = ENOSYS; \
            return SIG_ERR; \
        } \
        real = fn; \
    } \
    filc_note_signal(sig, (void *)handler); \
    return fn(sig, handler); \
}

#define FILC_SIGACT_WRAP(wrap, name) \
int wrap(int sig, const struct sigaction *act, struct sigaction *old) \
{ \
    static filc_sigact_fn real; \
    filc_sigact_fn fn = real; \
    if (!fn) { \
        fn = (filc_sigact_fn)dlsym(RTLD_DEFAULT, name); \
        if (!fn) { \
            errno = ENOSYS; \
            return -1; \
        } \
        real = fn; \
    } \
    if (act) \
        filc_note_signal(sig, (void *)act->sa_handler); \
    return fn(sig, act, old); \
}

FILC_SIGNAL_WRAP(filc_wrap_signal, "signal")
FILC_SIGNAL_WRAP(filc_wrap_ssignal, "ssignal")
FILC_SIGNAL_WRAP(filc_wrap_bsd_signal, "bsd_signal")
FILC_SIGNAL_WRAP(filc_wrap_sysv_signal, "sysv_signal")
FILC_SIGNAL_WRAP(filc_wrap___sysv_signal, "__sysv_signal")
FILC_SIGNAL_WRAP(filc_wrap_sigset, "sigset")
FILC_SIGACT_WRAP(filc_wrap_sigaction, "sigaction")
FILC_SIGACT_WRAP(filc_wrap___sigaction, "__sigaction")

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
