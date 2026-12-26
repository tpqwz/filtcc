/* Included by filc_rt.c. Checked environment, FILE*, and stdio
 * passthrough. */

/* Publish strlen+1 of a libc-owned string. The application must not
 * modify it, so the cover is read-only. A null return clears the cap. */
static char *filc_libc_str(char *s)
{
    size_t n;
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

char *filc_strerror(int err)
{
    return filc_libc_str(strerror(err));
}

char *filc_strsignal(int sig)
{
    return filc_libc_str(strsignal(sig));
}

/* XSI strerror_r. This file defines _GNU_SOURCE, so the C name
 * strerror_r would be the GNU function. User code calls this symbol. */
extern int __xpg_strerror_r(int errnum, char *buf, size_t buflen);

int filc_strerror_r(int err, void *bl, char *buf, size_t n)
{
    if (n)
        filc_check(bl, buf, n, 1);
    return __xpg_strerror_r(err, buf, n);
}

char *filc_strerror_l(int err, locale_t loc)
{
    return filc_libc_str(strerror_l(err, loc));
}

/* Cover strlen+1 of the libc string. lower == that pointer, and the
 * bytes stay writable. A missing variable returns NULL. */
static char *filc_env_get(void *lower, const char *name, int secure)
{
    char *r;
    size_t n;
    filc_strlen(lower, name);
    r = secure ? secure_getenv(name) : getenv(name);
    if (!r)
        return NULL;
    n = strlen(r);
    if (n == (size_t)-1)
        filc_panic("out of bounds");
    filc_cover(r, n + 1, 0);
    return r;
}

/* libc does not publish a return capability. The caller of an
 * unintercepted pointer function still does filc_get_ret, so a stale
 * lower (whatever the previous call returned) is checked against the
 * errno address and panics "out of bounds". Cover the int and publish
 * it. The address is per-thread and stable; cover is idempotent. */
int *__errno_location(void)
{
    static int *(*real)(void);
    static int looked;
    static __thread int local;
    int *p;

    /* Hosted -filc uses the host libc errno. Nostdlib has no next
     * definition, so the weak dlsym returns null and this thread keeps
     * its own int. */
    if (!looked) {
        looked = 1;
        real = (int *(*)(void))dlsym(RTLD_NEXT, "__errno_location");
    }
    p = real ? real() : &local;
    if (filc_in_errno)
        return p;
    filc_in_errno = 1;
    if (p)
        filc_cover(p, sizeof(int), 0);
    filc_ret_cap = p;
    filc_in_errno = 0;
    return p;
}

char *filc_getenv(void *lower, const char *name)
{
    return filc_env_get(lower, name, 0);
}

char *filc_secure_getenv(void *lower, const char *name)
{
    return filc_env_get(lower, name, 1);
}

int filc_setenv(void *nl, const char *name, void *vl, const char *value,
    int overwrite)
{
    filc_strlen(nl, name);
    filc_strlen(vl, value);
    return setenv(name, value, overwrite);
}

int filc_unsetenv(void *lower, const char *name)
{
    filc_strlen(lower, name);
    return unsetenv(name);
}

int filc_putenv(void *lower, char *string)
{
    filc_strlen(lower, string);
    return putenv(string);
}

/* has_mode is 0 when the caller omitted open's optional mode. */
int filc_open(void *lower, const char *path, int flags, unsigned mode,
    int has_mode)
{
    filc_strlen(lower, path);
    if (has_mode)
        return filc_host_open_mode(path, flags, mode);
    return filc_host_open(path, flags);
}

/* FILE* is opaque. The caller keeps using the libc pointer bits. */
FILE *filc_fopen(void *pl, const char *path, void *ml, const char *mode)
{
    filc_strlen(pl, path);
    filc_strlen(ml, mode);
    return fopen(path, mode);
}

int filc_remove(void *pl, const char *path)
{
    filc_strlen(pl, path);
    return remove(path);
}

int filc_rename(void *ol, const char *old, void *nl, const char *newname)
{
    filc_strlen(ol, old);
    filc_strlen(nl, newname);
    return rename(old, newname);
}

FILE *filc_freopen(void *pl, const char *path, void *ml, const char *mode,
    FILE *stream)
{
    /* POSIX allows a null path: reopen the stream's current file. */
    if (path)
        filc_strlen(pl, path);
    filc_strlen(ml, mode);
    return freopen(path, mode, stream);
}

FILE *filc_fdopen(int fd, void *ml, const char *mode)
{
    filc_strlen(ml, mode);
    return fdopen(fd, mode);
}

int filc_puts(void *lower, const char *s)
{
    filc_strlen(lower, s);
    return puts(s);
}

int filc_fputs(void *lower, const char *s, FILE *stream)
{
    filc_strlen(lower, s);
    return fputs(s, stream);
}

int filc_fputws(void *lower, const wchar_t *s, FILE *stream)
{
    filc_wcslen(lower, s);
    return fputws(s, stream);
}

/* fclose, fflush, fputc, putchar, close, and lseek carry no buffer.
 * FILE* stays the libc pointer bits. fflush(NULL) flushes every stream.
 * fclose drops a heap buffer pinned by setvbuf, whether or not it
 * reports success: the stream is no longer associated with the file. */
static void filc_stdio_pin(FILE *fp, void *lower);
int filc_fclose(FILE *stream)
{
    int r = fclose(stream);
    filc_stdio_pin(stream, NULL);
    return r;
}

int filc_fflush(FILE *stream)
{
    return fflush(stream);
}

int filc_fputc(int c, FILE *stream)
{
    return fputc(c, stream);
}

int filc_putchar(int c)
{
    return putchar(c);
}

wint_t filc_fputwc(wchar_t wc, FILE *stream)
{
    return fputwc(wc, stream);
}

wint_t filc_putwchar(wchar_t wc)
{
    return putwchar(wc);
}

/* ungetwc pushes one wide character. A null stream returns WEOF. */
wint_t filc_ungetwc(wint_t wc, FILE *stream)
{
    return ungetwc(wc, stream);
}

/* ungetc pushes one byte. A null stream returns EOF. */
int filc_ungetc(int c, FILE *stream)
{
    return ungetc(c, stream);
}

void filc_clearerr(FILE *stream)
{
    clearerr(stream);
}

int filc_feof(FILE *stream)
{
    return feof(stream);
}

int filc_ferror(FILE *stream)
{
    return ferror(stream);
}

int filc_fileno(FILE *stream)
{
    return fileno(stream);
}

int filc_fflush_unlocked(FILE *stream)
{
    return fflush_unlocked(stream);
}

int filc_fgetc_unlocked(FILE *stream)
{
    return fgetc_unlocked(stream);
}

int filc_getchar_unlocked(void)
{
    return getchar_unlocked();
}

int filc_fputc_unlocked(int c, FILE *stream)
{
    return fputc_unlocked(c, stream);
}

int filc_putchar_unlocked(int c)
{
    return putchar_unlocked(c);
}

void filc_clearerr_unlocked(FILE *stream)
{
    clearerr_unlocked(stream);
}

int filc_feof_unlocked(FILE *stream)
{
    return feof_unlocked(stream);
}

int filc_ferror_unlocked(FILE *stream)
{
    return ferror_unlocked(stream);
}

int filc_fileno_unlocked(FILE *stream)
{
    return fileno_unlocked(stream);
}

void filc_flockfile(FILE *stream)
{
    flockfile(stream);
}

int filc_ftrylockfile(FILE *stream)
{
    return ftrylockfile(stream);
}

void filc_funlockfile(FILE *stream)
{
    funlockfile(stream);
}

int filc_fseek(FILE *stream, long offset, int whence)
{
    return fseek(stream, offset, whence);
}

long filc_ftell(FILE *stream)
{
    return ftell(stream);
}

void filc_rewind(FILE *stream)
{
    rewind(stream);
}

/* The position object is opaque. Check the whole fpos_t up front. */
int filc_fgetpos(FILE *stream, void *pl, fpos_t *pos)
{
    filc_check(pl, pos, sizeof(*pos), 1);
    return fgetpos(stream, pos);
}

int filc_fsetpos(FILE *stream, void *pl, const fpos_t *pos)
{
    filc_check(pl, (void *)pos, sizeof(*pos), 0);
    return fsetpos(stream, pos);
}

int filc_fseeko(FILE *stream, off_t offset, int whence)
{
    return fseeko(stream, offset, whence);
}

off_t filc_ftello(FILE *stream)
{
    return ftello(stream);
}

/* A heap buffer passed to stdio is not a filc root by itself: glibc
 * keeps the address inside FILE, which the collector does not scan.
 * Pin that object until the stream drops it. Stack objects are not
 * heap, so they are not pinned. */
struct filc_stdio_pin {
    FILE *fp;
    filc_object *obj;
};
static struct filc_stdio_pin *filc_stdio_pins;
static int filc_stdio_npins, filc_stdio_cap;

static void filc_stdio_pin(FILE *fp, void *lower)
{
    filc_object *o;
    int i;
    if (!fp)
        return;
    filc_lock();
    o = NULL;
    if (lower) {
        o = filc_lookup(lower);
        if (!o || !(o->flags & FILC_HEAP))
            o = NULL;
    }
    for (i = 0; i < filc_stdio_npins; i++) {
        if (filc_stdio_pins[i].fp != fp)
            continue;
        if (o) {
            filc_stdio_pins[i].obj = o;
        } else {
            filc_stdio_pins[i] = filc_stdio_pins[--filc_stdio_npins];
        }
        filc_unlock();
        return;
    }
    if (!o) {
        filc_unlock();
        return;
    }
    if (filc_stdio_npins >= filc_stdio_cap) {
        int nc = filc_stdio_cap ? filc_stdio_cap * 2 : 8;
        struct filc_stdio_pin *p;
        p = (struct filc_stdio_pin *)realloc(filc_stdio_pins,
            (size_t)nc * sizeof(*p));
        if (!p) {
            filc_unlock();
            filc_panic("out of memory");
        }
        filc_stdio_pins = p;
        filc_stdio_cap = nc;
    }
    filc_stdio_pins[filc_stdio_npins].fp = fp;
    filc_stdio_pins[filc_stdio_npins].obj = o;
    filc_stdio_npins++;
    filc_unlock();
}

/* Null means libc allocates the buffer. A heap buffer stays reachable
 * for the rest of the stream. A stack buffer is checked at this call. */
int filc_setvbuf(FILE *stream, void *bl, char *buf, int mode, size_t size)
{
    int r;
    if (buf)
        filc_check(bl, buf, size, 1);
    r = setvbuf(stream, buf, mode, size);
    if (r == 0)
        filc_stdio_pin(stream, buf ? bl : NULL);
    return r;
}

void filc_setbuf(FILE *stream, void *bl, char *buf)
{
    if (buf)
        filc_check(bl, buf, BUFSIZ, 1);
    setbuf(stream, buf);
    filc_stdio_pin(stream, buf ? bl : NULL);
}

int filc_close(int fd)
{
    return close(fd);
}

off_t filc_lseek(int fd, off_t offset, int whence)
{
    return lseek(fd, offset, whence);
}

void filc_perror(void *lower, const char *s)
{
    if (s)
        filc_strlen(lower, s);
    perror(s);
}

