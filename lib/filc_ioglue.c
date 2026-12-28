/* filc_ioglue.c - hosted -filc calls glibc for the runtime's own
 * open, read, close, and lseek, and for freeing buffers glibc
 * allocated. -filc -nostdlib uses the weak bodies
 * in filc_rt.c. The checked names live in filc_libc.c.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 */
#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

void filc_host_free(void *p)
{
    free(p);
}

int filc_host_open(const char *path, int flags)
{
    return open(path, flags);
}

int filc_host_open_mode(const char *path, int flags, unsigned mode)
{
    return open(path, flags, mode);
}

long filc_host_read(int fd, void *buf, unsigned long n)
{
    return read(fd, buf, n);
}

int filc_host_close(int fd)
{
    return close(fd);
}

long filc_host_lseek(int fd, long offset, int whence)
{
    return lseek(fd, offset, whence);
}
