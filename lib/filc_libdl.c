/* filc_libdl.c - dlopen, dlsym, dlclose, and dlerror for
 * -filc -nostdlib. Compiled with -filc, one object, so the four
 * names share the loader. A program that defines one of them
 * still gets this object if it calls another.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 */
extern void *filc_so_open(const char *file, int flags);
extern void *filc_so_sym(void *handle, const char *name);
extern int filc_so_close(void *handle);
extern char *filc_so_error(void);

static void filc_dl_cstr(const char *s)
{
    while (*s)
        s++;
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
