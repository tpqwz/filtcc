/* filc_host.c - symbols the runtime names when -filc -nostdlib
 * does not link host libc. A program compiled that way can define
 * malloc. The bodies here are only enough for the runtime's own
 * startup: one thread, no dynamic linker, panic text on fd 2.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 */
long filc_syscall(long n, long a, long b, long c, long d, long e, long f);

void abort(void)
{
    filc_syscall(231, 134, 0, 0, 0, 0, 0);
    for (;;)
        ;
}

/* Runtime calls filc_host_dl*. Public dl* names come from
 * filc_libdl.a. These hooks stay so startup does not call them. */
void *filc_host_dlopen(const char *file, int flags)
{
    (void)file;
    (void)flags;
    return 0;
}

void *filc_host_dlsym(void *handle, const char *name)
{
    (void)handle;
    (void)name;
    return 0;
}

int filc_host_dlclose(void *handle)
{
    (void)handle;
    return 0;
}

char *filc_host_dlerror(void)
{
    return 0;
}

void *filc_host_dlmopen(long lmid, const char *file, int flags)
{
    (void)lmid;
    (void)file;
    (void)flags;
    return 0;
}

void *filc_host_dlvsym(void *handle, const char *name, const char *version)
{
    (void)handle;
    (void)name;
    (void)version;
    return 0;
}

int filc_host_dladdr(const void *addr, void *info)
{
    (void)addr;
    (void)info;
    return 0;
}

int filc_host_dladdr1(const void *addr, void *info, void **extra, int flags)
{
    (void)addr;
    (void)info;
    (void)extra;
    (void)flags;
    return 0;
}

int filc_host_dlinfo(void *handle, int request, void *info)
{
    (void)handle;
    (void)request;
    (void)info;
    return 0;
}

int filc_host_dl_iterate_phdr(void *cb, void *data)
{
    (void)cb;
    (void)data;
    return 0;
}

long __isoc23_strtoimax(void) { return 0; }
long __isoc23_strtol(void) { return 0; }
long __isoc23_strtol_l(void) { return 0; }
long __isoc23_strtoll(void) { return 0; }
long __isoc23_strtoll_l(void) { return 0; }
long __isoc23_strtoul(void) { return 0; }
long __isoc23_strtoul_l(void) { return 0; }
long __isoc23_strtoull(void) { return 0; }
long __isoc23_strtoull_l(void) { return 0; }
long __isoc23_strtoumax(void) { return 0; }
long __isoc23_vfscanf(void) { return 0; }
long __isoc23_vfwscanf(void) { return 0; }
long __isoc23_vscanf(void) { return 0; }
long __isoc23_vsscanf(void) { return 0; }
long __isoc23_vswscanf(void) { return 0; }
long __isoc23_vwscanf(void) { return 0; }
long __isoc23_wcstoimax(void) { return 0; }
long __isoc23_wcstol(void) { return 0; }
long __isoc23_wcstol_l(void) { return 0; }
long __isoc23_wcstoll(void) { return 0; }
long __isoc23_wcstoll_l(void) { return 0; }
long __isoc23_wcstoul(void) { return 0; }
long __isoc23_wcstoul_l(void) { return 0; }
long __isoc23_wcstoull(void) { return 0; }
long __isoc23_wcstoull_l(void) { return 0; }
long __isoc23_wcstoumax(void) { return 0; }

/* The child and the parent both return here. The parent stays inside
 * the syscall until the child exits, so this cannot be a C frame. */
asm(
    ".text\n"
    ".globl vfork\n"
    "vfork:\n"
    "pop %rdx\n"
    "mov $58, %eax\n"
    "syscall\n"
    "push %rdx\n"
    "test %rax, %rax\n"
    "jns 1f\n"
    "cmp $-4095, %rax\n"
    "jb 1f\n"
    "neg %rax\n"
    "push %rax\n"
    "call __errno_location\n"
    "pop %rdx\n"
    "mov %edx, (%rax)\n"
    "mov $-1, %eax\n"
    "1:\n"
    "ret\n"
);
