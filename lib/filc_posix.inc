/* Included by filc_rt.c. Checked POSIX calls, paths, and exec. */

/* size*nmemb, or panic. The product is only the checked length; libc
 * still receives the original factors. */
static size_t filc_io_bytes(size_t size, size_t nmemb)
{
    if (size && nmemb > (size_t)-1 / size)
        filc_panic("out of bounds");
    return size * nmemb;
}

ssize_t filc_read(void *lower, int fd, void *buf, size_t count)
{
    filc_check(lower, buf, count, 1);
    return read(fd, buf, count);
}

/* The path is a string. The buffer is bufsiz bytes and is not
 * terminated by the call. A zero size does not write. */
ssize_t filc_readlink(void *pl, const char *path, void *bl, char *buf,
    size_t bufsiz)
{
    filc_strlen(pl, path);
    if (bufsiz)
        filc_check(bl, buf, bufsiz, 1);
    return readlink(path, buf, bufsiz);
}

ssize_t filc_readlinkat(int dirfd, void *pl, const char *path, void *bl,
    char *buf, size_t bufsiz)
{
    filc_strlen(pl, path);
    if (bufsiz)
        filc_check(bl, buf, bufsiz, 1);
    return readlinkat(dirfd, path, buf, bufsiz);
}

/* len bytes are writable. A zero length does not write. */
int filc_gethostname(void *bl, char *name, size_t len)
{
    if (len)
        filc_check(bl, name, len, 1);
    return gethostname(name, len);
}

int filc_getdomainname(void *bl, char *name, size_t len)
{
    if (len)
        filc_check(bl, name, len, 1);
    return getdomainname(name, len);
}

/* len bytes are writable. A zero length does not write, and buf
 * may be null. The return is the size glibc would store. */
size_t filc_confstr(int name, void *bl, char *buf, size_t len)
{
    if (len)
        filc_check(bl, buf, len, 1);
    return confstr(name, buf, len);
}

int filc_uname(void *bl, struct utsname *buf)
{
    filc_check(bl, buf, sizeof(*buf), 1);
    return uname(buf);
}

int filc_sysinfo(void *bl, struct sysinfo *info)
{
    filc_check(bl, info, sizeof(*info), 1);
    return sysinfo(info);
}

int filc_getrusage(int who, void *bl, struct rusage *usage)
{
    filc_check(bl, usage, sizeof(*usage), 1);
    return getrusage(who, usage);
}

int filc_getrlimit(int resource, void *bl, struct rlimit *rlim)
{
    filc_check(bl, rlim, sizeof(*rlim), 1);
    return getrlimit(resource, rlim);
}

/* A null buffer only asks for the clock. A real buffer is one
 * struct tms, writable. */
clock_t filc_times(void *bl, struct tms *buf)
{
    if (buf)
        filc_check(bl, buf, sizeof(*buf), 1);
    return times(buf);
}

int filc_gettimeofday(void *tl, struct timeval *tv, void *zl,
    struct timezone *tz)
{
    if (tv)
        filc_check(tl, tv, sizeof(*tv), 1);
    if (tz)
        filc_check(zl, tz, sizeof(*tz), 1);
    return gettimeofday(tv, tz);
}

int filc_clock_gettime(clockid_t clk, void *bl, struct timespec *tp)
{
    filc_check(bl, tp, sizeof(*tp), 1);
    return clock_gettime(clk, tp);
}

int filc_clock_getres(clockid_t clk, void *bl, struct timespec *tp)
{
    if (tp)
        filc_check(bl, tp, sizeof(*tp), 1);
    return clock_getres(clk, tp);
}

int filc_nanosleep(void *rl, const struct timespec *req, void *ml,
    struct timespec *rem)
{
    filc_check(rl, (void *)req, sizeof(*req), 0);
    if (rem)
        filc_check(ml, rem, sizeof(*rem), 1);
    return nanosleep(req, rem);
}

int filc_setrlimit(int resource, void *bl, const struct rlimit *rlim)
{
    filc_check(bl, (void *)rlim, sizeof(*rlim), 0);
    return setrlimit(resource, rlim);
}

int filc_getitimer(int which, void *bl, struct itimerval *cur)
{
    filc_check(bl, cur, sizeof(*cur), 1);
    return getitimer(which, cur);
}

int filc_setitimer(int which, void *nl, const struct itimerval *neu,
    void *ol, struct itimerval *old)
{
    filc_check(nl, (void *)neu, sizeof(*neu), 0);
    if (old)
        filc_check(ol, old, sizeof(*old), 1);
    return setitimer(which, neu, old);
}

int filc_sched_getaffinity(pid_t pid, size_t cpusetsize, void *ml,
    cpu_set_t *mask)
{
    if (cpusetsize)
        filc_check(ml, mask, cpusetsize, 1);
    return sched_getaffinity(pid, cpusetsize, mask);
}

int filc_sched_setaffinity(pid_t pid, size_t cpusetsize, void *ml,
    const cpu_set_t *mask)
{
    if (cpusetsize)
        filc_check(ml, (void *)mask, cpusetsize, 0);
    return sched_setaffinity(pid, cpusetsize, mask);
}

int filc_sigpending(void *sl, sigset_t *set)
{
    filc_check(sl, set, sizeof(*set), 1);
    return sigpending(set);
}

int filc_sigprocmask(int how, void *sl, const sigset_t *set, void *ol,
    sigset_t *old)
{
    if (set)
        filc_check(sl, (void *)set, sizeof(*set), 0);
    if (old)
        filc_check(ol, old, sizeof(*old), 1);
    return sigprocmask(how, set, old);
}

int filc_sigemptyset(void *sl, sigset_t *set)
{
    filc_check(sl, set, sizeof(*set), 1);
    return sigemptyset(set);
}

int filc_sigfillset(void *sl, sigset_t *set)
{
    filc_check(sl, set, sizeof(*set), 1);
    return sigfillset(set);
}

int filc_sigaddset(void *sl, sigset_t *set, int sig)
{
    filc_check(sl, set, sizeof(*set), 1);
    return sigaddset(set, sig);
}

int filc_sigdelset(void *sl, sigset_t *set, int sig)
{
    filc_check(sl, set, sizeof(*set), 1);
    return sigdelset(set, sig);
}

int filc_sigismember(void *sl, const sigset_t *set, int sig)
{
    filc_check(sl, (void *)set, sizeof(*set), 0);
    return sigismember(set, sig);
}

int filc_sigaltstack(void *sl, const stack_t *ss, void *ol, stack_t *old)
{
    if (ss)
        filc_check(sl, (void *)ss, sizeof(*ss), 0);
    if (old)
        filc_check(ol, old, sizeof(*old), 1);
    return sigaltstack(ss, old);
}

int filc_sched_getparam(pid_t pid, void *pl, struct sched_param *param)
{
    filc_check(pl, param, sizeof(*param), 1);
    return sched_getparam(pid, param);
}

int filc_sched_setparam(pid_t pid, void *pl, const struct sched_param *param)
{
    filc_check(pl, (void *)param, sizeof(*param), 0);
    return sched_setparam(pid, param);
}

int filc_sched_rr_get_interval(pid_t pid, void *tl, struct timespec *tp)
{
    filc_check(tl, tp, sizeof(*tp), 1);
    return sched_rr_get_interval(pid, tp);
}

int filc_clock_nanosleep(clockid_t clk, int flags, void *rl,
    const struct timespec *req, void *ml, struct timespec *rem)
{
    filc_check(rl, (void *)req, sizeof(*req), 0);
    if (rem)
        filc_check(ml, rem, sizeof(*rem), 1);
    return clock_nanosleep(clk, flags, req, rem);
}

int filc_pipe(void *bl, int *fds)
{
    filc_check(bl, fds, 2 * sizeof(int), 1);
    return pipe(fds);
}

int filc_poll(void *bl, struct pollfd *fds, nfds_t nfds, int timeout)
{
    size_t bytes;
    if (nfds) {
        if (nfds > (size_t)-1 / sizeof(*fds))
            filc_panic("out of bounds");
        bytes = (size_t)nfds * sizeof(*fds);
        filc_check(bl, fds, bytes, 1);
    }
    return poll(fds, nfds, timeout);
}

int filc_statvfs(void *pl, const char *path, void *bl, struct statvfs *buf)
{
    filc_strlen(pl, path);
    filc_check(bl, buf, sizeof(*buf), 1);
    return statvfs(path, buf);
}

int filc_fstatvfs(int fd, void *bl, struct statvfs *buf)
{
    filc_check(bl, buf, sizeof(*buf), 1);
    return fstatvfs(fd, buf);
}

int filc_getgroups(int size, void *bl, gid_t *list)
{
    size_t bytes;
    if (size > 0) {
        if ((size_t)size > (size_t)-1 / sizeof(gid_t))
            filc_panic("out of bounds");
        bytes = (size_t)size * sizeof(gid_t);
        filc_check(bl, list, bytes, 1);
    }
    return getgroups(size, list);
}

int filc_select(int nfds, void *rl, fd_set *readfds, void *wl, fd_set *writefds,
    void *el, fd_set *exceptfds, void *tl, struct timeval *timeout)
{
    if (readfds)
        filc_check(rl, readfds, sizeof(*readfds), 1);
    if (writefds)
        filc_check(wl, writefds, sizeof(*writefds), 1);
    if (exceptfds)
        filc_check(el, exceptfds, sizeof(*exceptfds), 1);
    if (timeout)
        filc_check(tl, timeout, sizeof(*timeout), 1);
    return select(nfds, readfds, writefds, exceptfds, timeout);
}

int filc_unlink(void *pl, const char *path)
{
    filc_strlen(pl, path);
    return unlink(path);
}

int filc_rmdir(void *pl, const char *path)
{
    filc_strlen(pl, path);
    return rmdir(path);
}

int filc_mkdir(void *pl, const char *path, mode_t mode)
{
    filc_strlen(pl, path);
    return mkdir(path, mode);
}

int filc_chdir(void *pl, const char *path)
{
    filc_strlen(pl, path);
    return chdir(path);
}

int filc_chmod(void *pl, const char *path, mode_t mode)
{
    filc_strlen(pl, path);
    return chmod(path, mode);
}

int filc_access(void *pl, const char *path, int mode)
{
    filc_strlen(pl, path);
    return access(path, mode);
}

int filc_chown(void *pl, const char *path, uid_t uid, gid_t gid)
{
    filc_strlen(pl, path);
    return chown(path, uid, gid);
}

int filc_symlink(void *tl, const char *target, void *ll, const char *linkpath)
{
    filc_strlen(tl, target);
    filc_strlen(ll, linkpath);
    return symlink(target, linkpath);
}

int filc_link(void *ol, const char *old, void *nl, const char *newname)
{
    filc_strlen(ol, old);
    filc_strlen(nl, newname);
    return link(old, newname);
}

int filc_truncate(void *pl, const char *path, off_t length)
{
    filc_strlen(pl, path);
    return truncate(path, length);
}

int filc_mkstemp(void *tl, char *template)
{
    size_t n;
    filc_strlen(tl, template);
    n = strlen(template) + 1;
    filc_check(tl, template, n, 1);
    return mkstemp(template);
}

/* The suffix length only tells glibc where XXXXXX sits. The whole
 * template, including its terminator, is what gets written. */
int filc_mkostemp(void *tl, char *template, int flags)
{
    size_t n;
    filc_strlen(tl, template);
    n = strlen(template) + 1;
    filc_check(tl, template, n, 1);
    return mkostemp(template, flags);
}

int filc_mkstemps(void *tl, char *template, int suffixlen)
{
    size_t n;
    filc_strlen(tl, template);
    n = strlen(template) + 1;
    filc_check(tl, template, n, 1);
    return mkstemps(template, suffixlen);
}

int filc_mkostemps(void *tl, char *template, int suffixlen, int flags)
{
    size_t n;
    filc_strlen(tl, template);
    n = strlen(template) + 1;
    filc_check(tl, template, n, 1);
    return mkostemps(template, suffixlen, flags);
}

static void filc_iov_check(void *il, const struct iovec *iov, int iovcnt,
    int writing)
{
    int i;
    size_t bytes;
    if (iovcnt < 0)
        filc_panic("out of bounds");
    if (iovcnt == 0)
        return;
    if ((size_t)iovcnt > (size_t)-1 / sizeof(*iov))
        filc_panic("out of bounds");
    bytes = (size_t)iovcnt * sizeof(*iov);
    filc_check(il, (void *)iov, bytes, 0);
    for (i = 0; i < iovcnt; i++) {
        void *cap;
        if (!iov[i].iov_len)
            continue;
        cap = filc_load_cap(il, (void *)&iov[i].iov_base);
        filc_check(cap, iov[i].iov_base, iov[i].iov_len, writing);
    }
}

ssize_t filc_readv(int fd, void *il, const struct iovec *iov, int iovcnt)
{
    filc_iov_check(il, iov, iovcnt, 1);
    return readv(fd, iov, iovcnt);
}

ssize_t filc_writev(int fd, void *il, const struct iovec *iov, int iovcnt)
{
    filc_iov_check(il, iov, iovcnt, 0);
    return writev(fd, iov, iovcnt);
}

pid_t filc_waitpid(pid_t pid, void *sl, int *status, int options)
{
    if (status)
        filc_check(sl, status, sizeof(*status), 1);
    return waitpid(pid, status, options);
}

ssize_t filc_getrandom(void *bl, void *buf, size_t buflen, unsigned int flags)
{
    if (buflen)
        filc_check(bl, buf, buflen, 1);
    return getrandom(buf, buflen, flags);
}

int filc_openat(int dirfd, void *pl, const char *path, int flags,
    unsigned mode, int has_mode)
{
    filc_strlen(pl, path);
    if (has_mode)
        return openat(dirfd, path, flags, (mode_t)mode);
    return openat(dirfd, path, flags);
}

int filc_unlinkat(int dirfd, void *pl, const char *path, int flags)
{
    filc_strlen(pl, path);
    return unlinkat(dirfd, path, flags);
}

int filc_mkdirat(int dirfd, void *pl, const char *path, mode_t mode)
{
    filc_strlen(pl, path);
    return mkdirat(dirfd, path, mode);
}

int filc_symlinkat(void *tl, const char *target, int dirfd, void *ll,
    const char *linkpath)
{
    filc_strlen(tl, target);
    filc_strlen(ll, linkpath);
    return symlinkat(target, dirfd, linkpath);
}

int filc_linkat(int olddfd, void *ol, const char *old, int newdfd, void *nl,
    const char *newname, int flags)
{
    filc_strlen(ol, old);
    filc_strlen(nl, newname);
    return linkat(olddfd, old, newdfd, newname, flags);
}

int filc_renameat(int olddfd, void *ol, const char *old, int newdfd, void *nl,
    const char *newname)
{
    filc_strlen(ol, old);
    filc_strlen(nl, newname);
    return renameat(olddfd, old, newdfd, newname);
}

int filc_fchmodat(int dirfd, void *pl, const char *path, mode_t mode, int flags)
{
    filc_strlen(pl, path);
    return fchmodat(dirfd, path, mode, flags);
}

int filc_lchown(void *pl, const char *path, uid_t uid, gid_t gid)
{
    filc_strlen(pl, path);
    return lchown(path, uid, gid);
}

char *filc_mkdtemp(void *tl, char *template)
{
    char *r;
    size_t n;
    filc_strlen(tl, template);
    n = strlen(template) + 1;
    filc_check(tl, template, n, 1);
    r = mkdtemp(template);
    filc_ret_cap = r ? tl : NULL;
    return r;
}

int filc_futimens(int fd, void *tl, const struct timespec *times)
{
    if (times)
        filc_check(tl, (void *)times, 2 * sizeof(*times), 0);
    return futimens(fd, times);
}

int filc_utimensat(int dirfd, void *pl, const char *path, void *tl,
    const struct timespec *times, int flags)
{
    if (path)
        filc_strlen(pl, path);
    if (times)
        filc_check(tl, (void *)times, 2 * sizeof(*times), 0);
    return utimensat(dirfd, path, times, flags);
}

int filc_fstatat(int dirfd, void *pl, const char *path, void *bl,
    struct stat *buf, int flags)
{
    filc_strlen(pl, path);
    filc_check(bl, buf, sizeof(*buf), 1);
    return fstatat(dirfd, path, buf, flags);
}

int filc_faccessat(int dirfd, void *pl, const char *path, int mode, int flags)
{
    filc_strlen(pl, path);
    return faccessat(dirfd, path, mode, flags);
}

int filc_fchownat(int dirfd, void *pl, const char *path, uid_t uid, gid_t gid,
    int flags)
{
    filc_strlen(pl, path);
    return fchownat(dirfd, path, uid, gid, flags);
}

ssize_t filc_preadv(int fd, void *il, const struct iovec *iov, int iovcnt,
    off_t offset)
{
    filc_iov_check(il, iov, iovcnt, 1);
    return preadv(fd, iov, iovcnt, offset);
}

ssize_t filc_pwritev(int fd, void *il, const struct iovec *iov, int iovcnt,
    off_t offset)
{
    filc_iov_check(il, iov, iovcnt, 0);
    return pwritev(fd, iov, iovcnt, offset);
}

int filc_posix_memalign(void *ml, void **memptr, size_t alignment, size_t size)
{
    void *p;
    filc_check(ml, memptr, sizeof(*memptr), 1);
    if (!alignment || (alignment & (alignment - 1))
        || (alignment % sizeof(void *)))
        return EINVAL;
    if (size)
        p = filc_alloc_heap_at(size, alignment, 0);
    else
        p = filc_malloc(0);
    if (!p)
        return ENOMEM;
    filc_store_ptr(ml, memptr, p, (uintptr_t)p);
    return 0;
}

int filc_getentropy(void *bl, void *buf, size_t length)
{
    if (length)
        filc_check(bl, buf, length, 1);
    return getentropy(buf, length);
}

static void filc_sigact_check(void *al, struct sigaction *act)
{
    void (*h)(int);
    void *cap;
    h = act->sa_handler;
    if (h == SIG_DFL || h == SIG_IGN)
        return;
    cap = filc_load_cap(al, (void *)&act->sa_handler);
    if (!cap)
        cap = (void *)h;
    filc_check_func(cap, (void *)h);
}

static void filc_sigact_publish(void *ol, struct sigaction *old)
{
    void (*h)(int);
    filc_object *o;
    h = old->sa_handler;
    if (h == SIG_DFL || h == SIG_IGN)
        return;
    filc_lock();
    o = filc_lookup((void *)h);
    filc_unlock();
    if (o && (o->flags & FILC_FUNC) && o->payload == (void *)h)
        filc_store_ptr(ol, (void *)&old->sa_handler, (void *)h, (uintptr_t)h);
}

int filc_sigaction(int sig, void *al, const struct sigaction *act, void *ol,
    struct sigaction *old)
{
    int r;
    if (act) {
        filc_check(al, (void *)act, sizeof(*act), 0);
        filc_sigact_check(al, (struct sigaction *)act);
        filc_note_handler(sig, (unsigned long)act->sa_handler);
    }
    if (old)
        filc_check(ol, old, sizeof(*old), 1);
    r = sigaction(sig, act, old);
    if (r == 0 && old)
        filc_sigact_publish(ol, old);
    return r;
}

int filc_pselect(int nfds, void *rl, fd_set *readfds, void *wl, fd_set *writefds,
    void *el, fd_set *exceptfds, void *tl, const struct timespec *timeout,
    void *sl, const sigset_t *mask)
{
    if (readfds)
        filc_check(rl, readfds, sizeof(*readfds), 1);
    if (writefds)
        filc_check(wl, writefds, sizeof(*writefds), 1);
    if (exceptfds)
        filc_check(el, exceptfds, sizeof(*exceptfds), 1);
    if (timeout)
        filc_check(tl, (void *)timeout, sizeof(*timeout), 0);
    if (mask)
        filc_check(sl, (void *)mask, sizeof(*mask), 0);
    return pselect(nfds, readfds, writefds, exceptfds, timeout, mask);
}

int filc_ppoll(void *fl, struct pollfd *fds, nfds_t nfds, void *tl,
    const struct timespec *timeout, void *sl, const sigset_t *mask)
{
    size_t bytes;
    if (nfds) {
        if (nfds > (size_t)-1 / sizeof(*fds))
            filc_panic("out of bounds");
        bytes = (size_t)nfds * sizeof(*fds);
        filc_check(fl, fds, bytes, 1);
    }
    if (timeout)
        filc_check(tl, (void *)timeout, sizeof(*timeout), 0);
    if (mask)
        filc_check(sl, (void *)mask, sizeof(*mask), 0);
    return ppoll(fds, nfds, timeout, mask);
}

ssize_t filc_write(void *lower, int fd, const void *buf, size_t count)
{
    filc_check(lower, (void *)buf, count, 0);
    return write(fd, buf, count);
}

ssize_t filc_pread(void *lower, int fd, void *buf, size_t count, off_t offset)
{
    filc_check(lower, buf, count, 1);
    return pread(fd, buf, count, offset);
}

ssize_t filc_pwrite(void *lower, int fd, const void *buf, size_t count,
    off_t offset)
{
    filc_check(lower, (void *)buf, count, 0);
    return pwrite(fd, buf, count, offset);
}

size_t filc_fread(void *lower, void *ptr, size_t size, size_t nmemb, FILE *stream)
{
    filc_check(lower, ptr, filc_io_bytes(size, nmemb), 1);
    return fread(ptr, size, nmemb, stream);
}

size_t filc_fwrite(void *lower, const void *ptr, size_t size, size_t nmemb,
    FILE *stream)
{
    filc_check(lower, (void *)ptr, filc_io_bytes(size, nmemb), 0);
    return fwrite(ptr, size, nmemb, stream);
}

size_t filc_fread_unlocked(void *lower, void *ptr, size_t size, size_t nmemb,
    FILE *stream)
{
    filc_check(lower, ptr, filc_io_bytes(size, nmemb), 1);
    return fread_unlocked(ptr, size, nmemb, stream);
}

size_t filc_fwrite_unlocked(void *lower, const void *ptr, size_t size,
    size_t nmemb, FILE *stream)
{
    filc_check(lower, (void *)ptr, filc_io_bytes(size, nmemb), 0);
    return fwrite_unlocked(ptr, size, nmemb, stream);
}

/* fgets may return an interior pointer. The capability stays the buffer. */
char *filc_fgets(void *lower, char *s, int size, FILE *stream)
{
    char *r;
    if (size < 0)
        filc_panic("out of bounds");
    filc_check(lower, s, (size_t)size, 1);
    r = fgets(s, size, stream);
    filc_ret_cap = r ? lower : NULL;
    return r;
}

/* Same as fgets, but n counts wchar_t. n < 0 panics before libc.
 * n == 0 is a size-0 check. An interior return keeps the buffer. */
wchar_t *filc_fgetws(void *lower, wchar_t *s, int n, FILE *stream)
{
    wchar_t *r;
    if (n < 0)
        filc_panic("out of bounds");
    filc_check(lower, s, n ? filc_wbytes((size_t)n) : 0, 1);
    r = fgetws(s, n, stream);
    filc_ret_cap = r ? lower : NULL;
    return r;
}

/* True when ptr is the base of a live filc heap object. getline may
 * replace that object. A stack buffer is not freed. */
static int filc_heap_base(void *lower, void *ptr)
{
    filc_object *o;
    int yes;
    if (!lower || !ptr)
        return 0;
    filc_lock();
    o = filc_lookup(lower);
    yes = o && ptr == o->payload && (o->flags & FILC_HEAP)
        && !(o->flags & FILC_FREE);
    filc_unlock();
    return yes;
}

/* Read into a private libc buffer, then copy. libc must not realloc a
 * filc pointer: the heap header sits below the payload. *n is the
 * caller's size, not glibc's private allocation. A line that fits is
 * copied into the existing object. A heap object that is too small is
 * quarantined and replaced. Anything else is too small to grow. */
ssize_t filc_getdelim(void *pl, char **lineptr, void *nl, size_t *n,
    int delim, FILE *stream)
{
    char *old, *fresh, *copy;
    size_t oldn, fn, need;
    ssize_t r;
    void *old_cap;

    filc_check(pl, lineptr, sizeof(char *), 1);
    filc_check(nl, n, sizeof(size_t), 1);
    old = *lineptr;
    oldn = *n;
    old_cap = NULL;
    if (old) {
        old_cap = filc_load_cap(pl, lineptr);
        filc_check(old_cap, old, oldn, 1);
    }
    fresh = NULL;
    fn = 0;
    r = getdelim(&fresh, &fn, delim, stream);
    /* EOF or error leaves an existing caller buffer alone. */
    if (r < 0 && old) {
        filc_libc_free(fresh);
        return -1;
    }
    if (r >= 0) {
        if (!fresh || fn < (size_t)r + 1)
            filc_panic("out of bounds");
        need = (size_t)r + 1;
        if (old && oldn >= need) {
            memcpy(old, fresh, need);
            filc_libc_free(fresh);
            return r;
        }
    } else if (!fresh || fn == 0) {
        filc_libc_free(fresh);
        return r;
    }
    /* A new object. On success fn is glibc's allocation, at least the
     * line and its NUL. On EOF with a null pointer, glibc still
     * allocates and we publish that buffer. */
    if (old && !filc_heap_base(old_cap, old)) {
        filc_libc_free(fresh);
        filc_panic("out of bounds");
    }
    copy = filc_malloc(fn);
    if (!copy) {
        filc_libc_free(fresh);
        return -1;
    }
    memcpy(copy, fresh, fn);
    filc_libc_free(fresh);
    if (old)
        filc_free(old_cap, old);
    filc_store_ptr(pl, lineptr, copy, (uintptr_t)copy);
    *n = fn;
    return r;
}

ssize_t filc_getline(void *pl, char **lineptr, void *nl, size_t *n,
    FILE *stream)
{
    return filc_getdelim(pl, lineptr, nl, n, '\n', stream);
}

/* fgetc, getc, and getchar write no caller memory. A loop that stores
 * the result is checked at that store. */
int filc_fgetc(FILE *stream)
{
    return fgetc(stream);
}

int filc_getchar(void)
{
    return getchar();
}

/* One wide character. The caller buffer, if any, is checked at the store. */
wint_t filc_fgetwc(FILE *stream)
{
    return fgetwc(stream);
}

wint_t filc_getwchar(void)
{
    return getwchar();
}

/* A caller buffer must be writable for size bytes. The glibc extension
 * getcwd(NULL, size) mallocs; that pointer would be foreign, so copy it
 * into a filc heap object of the same size (or the path length if size
 * is 0) and free the libc buffer. */
char *filc_getcwd(void *lower, char *buf, size_t size)
{
    char *r;
    if (!buf) {
        size_t n;
        char *d;
        r = getcwd(NULL, size);
        if (!r) {
            filc_ret_cap = NULL;
            return NULL;
        }
        n = size ? size : strlen(r) + 1;
        d = filc_malloc(n);
        if (!d) {
            filc_libc_free(r);
            filc_ret_cap = NULL;
            return NULL;
        }
        memcpy(d, r, n);
        filc_libc_free(r);
        filc_ret_cap = d;
        return d;
    }
    filc_check(lower, buf, size, 1);
    r = getcwd(buf, size);
    filc_ret_cap = r ? lower : NULL;
    return r;
}

/* A caller buffer is PATH_MAX bytes. realpath(path, NULL) mallocs;
 * that pointer would be foreign, so copy strlen+1 into a filc heap
 * object and free the libc buffer. */
char *filc_realpath(void *pl, const char *path, void *bl, char *buf)
{
    char *r;
    filc_strlen(pl, path);
    if (!buf) {
        size_t n;
        char *d;
        r = realpath(path, NULL);
        if (!r) {
            filc_ret_cap = NULL;
            return NULL;
        }
        n = strlen(r) + 1;
        d = filc_malloc(n);
        if (!d) {
            filc_libc_free(r);
            filc_ret_cap = NULL;
            return NULL;
        }
        memcpy(d, r, n);
        filc_libc_free(r);
        filc_ret_cap = d;
        return d;
    }
    filc_check(bl, buf, PATH_MAX, 1);
    r = realpath(path, buf);
    filc_ret_cap = r ? bl : NULL;
    return r;
}

/* Always allocates. The glibc buffer is copied into a filc string. */
char *filc_canonicalize_file_name(void *pl, const char *path)
{
    char *r, *d;
    size_t n;
    filc_strlen(pl, path);
    r = canonicalize_file_name(path);
    if (!r) {
        filc_ret_cap = NULL;
        return NULL;
    }
    n = strlen(r) + 1;
    d = filc_malloc(n);
    if (!d) {
        filc_libc_free(r);
        filc_ret_cap = NULL;
        return NULL;
    }
    memcpy(d, r, n);
    filc_libc_free(r);
    filc_ret_cap = d;
    return d;
}

/* A length of 0 does not write. These return an errno value. */
int filc_getlogin_r(void *bl, char *buf, size_t len)
{
    if (len)
        filc_check(bl, buf, len, 1);
    return getlogin_r(buf, len);
}

int filc_ttyname_r(int fd, void *bl, char *buf, size_t len)
{
    if (len)
        filc_check(bl, buf, len, 1);
    return ttyname_r(fd, buf, len);
}

int filc_ptsname_r(int fd, void *bl, char *buf, size_t len)
{
    if (len)
        filc_check(bl, buf, len, 1);
    return ptsname_r(fd, buf, len);
}

/* A NULL-terminated list of C strings. allow_null is for envp, which
 * inherits the current environment. argv itself may not be null. */
static void filc_cstr_array(void *al, char *const *v, int allow_null)
{
    size_t i;
    if (!v) {
        if (allow_null)
            return;
        filc_panic("out of bounds");
    }
    for (i = 0; ; i++) {
        char *s;
        void *cap;
        if (i == (size_t)-1 / sizeof(char *))
            filc_panic("out of bounds");
        filc_check(al, (char *)v + i * sizeof(char *), sizeof(char *), 0);
        s = v[i];
        if (!s)
            return;
        cap = filc_load_cap(al, (void *)&v[i]);
        filc_strlen(cap, s);
    }
}

/* A null pointer is the end of an execl argument list, not a string. */
void filc_strlen_or_null(void *lower, const char *s)
{
    if (s)
        filc_strlen(lower, s);
}

/* Direct execle passes envp here. A null list inherits. */
void filc_check_cstrs(void *al, char *const *v, int allow_null)
{
    filc_cstr_array(al, v, allow_null);
}

int filc_execv(void *pl, const char *path, void *al, char *const *argv)
{
    filc_strlen(pl, path);
    filc_cstr_array(al, argv, 0);
    return execv(path, argv);
}

int filc_execvp(void *pl, const char *file, void *al, char *const *argv)
{
    filc_strlen(pl, file);
    filc_cstr_array(al, argv, 0);
    return execvp(file, argv);
}

int filc_execve(void *pl, const char *path, void *al, char *const *argv,
    void *el, char *const *envp)
{
    filc_strlen(pl, path);
    filc_cstr_array(al, argv, 0);
    filc_cstr_array(el, envp, 1);
    return execve(path, argv, envp);
}

int filc_execvpe(void *pl, const char *file, void *al, char *const *argv,
    void *el, char *const *envp)
{
    filc_strlen(pl, file);
    filc_cstr_array(al, argv, 0);
    filc_cstr_array(el, envp, 1);
    return execvpe(file, argv, envp);
}

int filc_fexecve(int fd, void *al, char *const *argv, void *el,
    char *const *envp)
{
    filc_cstr_array(al, argv, 0);
    filc_cstr_array(el, envp, 1);
    return fexecve(fd, argv, envp);
}

int filc_execveat(int dirfd, void *pl, const char *path, void *al,
    char *const *argv, void *el, char *const *envp, int flags)
{
    filc_strlen(pl, path);
    filc_cstr_array(al, argv, 0);
    filc_cstr_array(el, envp, 1);
    return execveat(dirfd, path, argv, envp, flags);
}

int filc_system(void *cl, const char *cmd)
{
    if (cmd)
        filc_strlen(cl, cmd);
    return system(cmd);
}

/* FILE* stays a libc pointer. Both strings must be terminated. */
FILE *filc_popen(void *cl, const char *cmd, void *ml, const char *mode)
{
    filc_strlen(cl, cmd);
    filc_strlen(ml, mode);
    return popen(cmd, mode);
}

static int filc_spawn(void *pidl, pid_t *pid, void *pathl, const char *path,
    void *fal, const posix_spawn_file_actions_t *fa,
    void *atl, const posix_spawnattr_t *attr,
    void *al, char *const *argv, void *el, char *const *envp, int search)
{
    if (pid)
        filc_check(pidl, pid, sizeof(*pid), 1);
    filc_strlen(pathl, path);
    if (fa)
        filc_check(fal, (void *)fa, sizeof(*fa), 0);
    if (attr)
        filc_check(atl, (void *)attr, sizeof(*attr), 0);
    filc_cstr_array(al, argv, 0);
    filc_cstr_array(el, envp, 1);
    if (search)
        return posix_spawnp(pid, path, fa, attr, argv, envp);
    return posix_spawn(pid, path, fa, attr, argv, envp);
}

int filc_posix_spawn(void *pidl, pid_t *pid, void *pathl, const char *path,
    void *fal, const posix_spawn_file_actions_t *fa,
    void *atl, const posix_spawnattr_t *attr,
    void *al, char *const *argv, void *el, char *const *envp)
{
    return filc_spawn(pidl, pid, pathl, path, fal, fa, atl, attr, al, argv,
        el, envp, 0);
}

int filc_posix_spawnp(void *pidl, pid_t *pid, void *pathl, const char *file,
    void *fal, const posix_spawn_file_actions_t *fa,
    void *atl, const posix_spawnattr_t *attr,
    void *al, char *const *argv, void *el, char *const *envp)
{
    return filc_spawn(pidl, pid, pathl, file, fal, fa, atl, attr, al, argv,
        el, envp, 1);
}

